#include <chrono>
#include <cstddef>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

extern "C" {
#include <mpi.h>
#include <stddef.h>
}

/**
 * @file ssp_sequencial.cpp
 * @brief Implementation of greedy solution to shortest super string.
 */

using namespace std;

const int PRINT_STR_MAX = 10;
const int MATRIX_INVALID = -1;
const int MATRIX_VALID = 1;
const int MTX_SIZE_MIN_REC = 16;
const int CACHE_LINE_SIZE = 64;
const int HEAD_NODE_ID = 0;

const int TAG_ARR = 1;
const int TAG_MSG = 2;
const int TAG_END = 3;

typedef enum : int {
    Invalidate = 1,
    Continue,
    Reduce,
    EndExec,
    InformSize
} MsgType;

typedef struct {
    int row;
    int col;
    int val;
} MatrixMaxValue;

typedef struct Msg {
    MsgType msgType;
    int row;
    int col;
    int val;
    int sizeOfEntries;
    int rank;

    void SetMax(MatrixMaxValue max) {
        this->row = max.row;
        this->col = max.col;
        this->val = max.val;
    }
    MatrixMaxValue GetMax() {
        return MatrixMaxValue{this->row, this->col, this->val};
    }
} Msg;

#define pos(m, r, c, s) m[(r) * s + c]

MatrixMaxValue FindMtxMaxSeq(int* matrix, int rows, int cols, int* invalidRows) {
    MatrixMaxValue max = {-1, -1, -1};

    max.val = pos(matrix, 0, 0, cols);
    max.col = 0;
    max.row = 0;
    for (int i = 0; i < rows; ++i) {
        if (invalidRows[i] == MATRIX_INVALID) {
            continue;
        }
        for (int j = 0; j < cols; ++j) {
            if (pos(matrix, i, j, cols) > max.val) {
                max.val = pos(matrix, i, j, cols);
                max.row = i;
                max.col = j;
            }
        }
    }

    return max;
}

int CalculateOverlap(const string& str1, const string& str2) {
    int overlap = 0;
    for (unsigned long i = 0, j = 0; i < str1.size(); ++i) {
        if (str1[i] == str2[j]) {
            ++overlap;
            ++j;
            if (j >= str2.size()) {
                return overlap;
            }
        } else {
            j = 0;
            overlap = 0;
        }
    }

    return overlap;
}

void ReduceMsg(void *inArr, void *inOutArr, int *len, MPI_Datatype *datatype) {
    Msg* in = (Msg *)inArr;
    Msg* inOut = (Msg *)inOutArr;

    for (int i = 0; i < *len; i++) {
        bool inPosIsGreater =
            (in[i].row > inOut[i].row) || (in[i].row == inOut[i].row && in[i].col > inOut[i].col);
        if ((in[i].val > inOut[i].val) || (in[i].val == inOut[i].val && inPosIsGreater)) {
            inOut[i] = in[i];
        }
    }
}

class NodeSspSolver {
  public:
    int globalCommRank;
    int globalCommSize;

    MPI_Datatype msgType;
    MPI_Op msgReduceOp;

    NodeSspSolver(int globalRank, int commSize) {
        this->globalCommRank = globalRank;
        this->globalCommSize = commSize;

        // cerr << "---------------------------------------------------" << "\n";
        // cerr << "Rank is " << this->globalCommRank << endl;
        // cerr << "Comm size is " << this->globalCommSize << endl;
        // cerr << "---------------------------------------------------" << "\n";

        /* register message type */
        int blockLengths[] = {1, 1, 1, 1, 1, 1};
        MPI_Datatype types[] = {MPI_INT, MPI_INT, MPI_INT, MPI_INT, MPI_INT, MPI_INT};
        MPI_Aint offsets[] = {offsetof(Msg, msgType),
                              offsetof(Msg, row),
                              offsetof(Msg, col),
                              offsetof(Msg, val),
                              offsetof(Msg, sizeOfEntries),
                              offsetof(Msg, rank)};

        if (MPI_Type_create_struct(6, blockLengths, offsets, types,
                                   &this->msgType)) {
            cerr << "Failed to create msg type" << endl;
        }
        if (MPI_Type_commit(&this->msgType)) {
            cerr << "Failed to commit message type" << endl;
        }
        if (MPI_Op_create(ReduceMsg, 1, &this->msgReduceOp)) {
            cerr << "Failed to create reduce operation" << endl;
        }
    }

    virtual ~NodeSspSolver() { MPI_Type_free(&this->msgType); }
    virtual int Init() = 0;
    virtual int Solve() = 0;
    virtual void Elapsed() = 0;
};

class NodeHead : public NodeSspSolver {
  private:
    vector<string> userInputs;
    vector<string> entries;
    string ssp;
    int* overlaps;
    int loadIndex;
    int loadSize;

    chrono::duration<double> elapsed;

    int IsSuperStringValid() {
        for (string& s : this->userInputs) {
            if (this->ssp.find(s) == string::npos) {
                return 0;
            }
        }
        return 1;
    }

    void GetUserInput() {
        int inputSize;
        cin >> inputSize;

        string entry;
        for (int i = 0; i < inputSize; ++i) {
            cin >> entry;
            this->entries.push_back(entry);
            this->userInputs.push_back(entry);
        }
    }

  public:
    NodeHead(int rank, int commSize) : NodeSspSolver(rank, commSize) {}

    virtual ~NodeHead() {
        delete[] this->overlaps;
    }

    virtual int Init() {
        this->GetUserInput();

        int div = this->entries.size() / this->globalCommSize;
        int mod = this->entries.size() % this->globalCommSize;

        this->loadIndex = this->globalCommRank * div;
        this->loadSize = (this->globalCommRank == this->globalCommSize - 1) ? div + mod : div;

        this->overlaps = new int[this->loadSize * this->entries.size()];

        for (int i = 0; i < this->loadSize; i++) {
            for (int j = 0; j < this->entries.size(); j++) {
                if ((i + loadIndex) == j) {
                    pos(overlaps, i, j, entries.size()) = MATRIX_INVALID;
                } else {
                    pos(overlaps, i, j, entries.size()) =
                        CalculateOverlap(entries[i + loadIndex], entries[j]);
                }
            }
        }

        int* buf = new int[(div + mod) * this->entries.size()];
        Msg message;

        if (div == 0) {
            cerr << "Not possible to divide tasks" << endl;
            MPI_Abort(MPI_COMM_WORLD, 1);
            return 1;
        }

        message.msgType = InformSize;
        message.sizeOfEntries = this->entries.size();
        MPI_Bcast(&message, 1, this->msgType, this->globalCommRank, MPI_COMM_WORLD);

        for (int i = 0; i < this->globalCommSize; i++) {
            if (i == this->globalCommRank) {
                continue;
            }

            int helperNodeLoadSize = (i == globalCommSize - 1) ? div + mod : div;
            int helperNodeLoadIndex = div * i;

            for (int row = 0; row < helperNodeLoadSize; row++) {
                for (int col = 0; col < this->entries.size(); col++) {
                    if ((row + helperNodeLoadIndex) == col) {
                        pos(buf, row, col, entries.size()) = MATRIX_INVALID;
                    } else {
                        pos(buf, row, col, entries.size()) =
                            CalculateOverlap(entries[row + helperNodeLoadIndex], entries[col]);
                    }
                }
            }

            if (MPI_Send(buf, helperNodeLoadSize * entries.size(), MPI_INT, i, TAG_ARR,
                            MPI_COMM_WORLD)) {
                cerr << "Failed to send overlaps to " << i << endl;
            }
        }

        delete[] buf;

        return 0;
    }

    virtual int Solve() {
        int remainingEntries = this->entries.size();
        int div = this->entries.size() / this->globalCommSize;

        Msg reduceSendMsg;
        Msg reduceRecvMsg;

        auto start = chrono::high_resolution_clock::now();

        int* stringOfRow = new int[entries.size()];
        int* rowOfString = new int[entries.size()];
        int* stringOfCol = new int[entries.size()];
        int* colOfString = new int[entries.size()];
        int* invalidRows = new int[this->loadSize];

        for (int i = 0; i < entries.size(); i++) {
            stringOfRow[i] = i;
            rowOfString[i] = i;
            stringOfCol[i] = i;
            colOfString[i] = i;
        }
        for (int i = 0; i < loadSize; i++) {
            invalidRows[i] = MATRIX_VALID;
        }

        for (; remainingEntries > 1; remainingEntries--) {
            MatrixMaxValue max;

            max = FindMtxMaxSeq(overlaps, loadSize, this->entries.size(), invalidRows);

            reduceSendMsg.msgType = Reduce;
            reduceSendMsg.SetMax(max);
            reduceSendMsg.rank = this->globalCommRank;

            MPI_Allreduce(&reduceSendMsg, &reduceRecvMsg, 1, msgType, this->msgReduceOp, MPI_COMM_WORLD);
            max = reduceRecvMsg.GetMax();
            max.row += reduceRecvMsg.rank * div;

            string concat = entries[stringOfRow[max.row]] + this->entries[stringOfCol[max.col]].substr(max.val);
            int posOfConcat = stringOfRow[max.row];
            this->entries[posOfConcat] = concat;

            int rowToChange = rowOfString[stringOfCol[max.col]];
            int colToChange = colOfString[stringOfRow[max.row]];
            int rowToRemove = max.row;
            int colToRemove = max.col;

            stringOfRow[rowToChange] = posOfConcat;
            stringOfCol[colToChange] = posOfConcat;
            rowOfString[posOfConcat] = rowToChange;
            colOfString[posOfConcat] = colToChange;
            stringOfRow[rowToRemove] = MATRIX_INVALID;
            stringOfCol[colToRemove] = MATRIX_INVALID;

            int rowToRemoveInNode = rowToRemove % div;
            int sourceRowToRemove = rowToRemove / div;

            if (sourceRowToRemove == globalCommSize) {
                sourceRowToRemove -= 1;
                rowToRemoveInNode = max.row - (sourceRowToRemove * div);
            }

            /* invalidating column 'col' */
            for (int i = 0; i < loadSize; i++) {
                pos(overlaps, i, colToRemove, entries.size()) = MATRIX_INVALID;
            }
            /* invalidating row 'row' */
            if (sourceRowToRemove == globalCommRank) {
                invalidRows[rowToRemoveInNode] = MATRIX_INVALID;
            }

            int sourceConcatRow = rowOfString[posOfConcat] / div;
            int concatRowInNode = rowOfString[posOfConcat] % div;
            int concatColInNode = colOfString[posOfConcat];

            if (sourceConcatRow == globalCommSize) {
                sourceConcatRow -= 1;
                concatRowInNode = max.row - (sourceConcatRow * div);
            }

            if (sourceConcatRow == globalCommRank) {
                pos(overlaps, concatRowInNode, concatColInNode, entries.size()) = MATRIX_INVALID;
            }
        }

        auto end = chrono::high_resolution_clock::now();
        this->elapsed = end - start;

        for (int i = 0; i < entries.size(); i++) {
            if (stringOfRow[i] != MATRIX_INVALID) {
                ssp = entries[stringOfRow[i]];
                break;
            }
        }

        delete[] stringOfCol;
        delete[] colOfString;
        delete[] stringOfRow;
        delete[] rowOfString;
        delete[] invalidRows;

        return 0;
    }

    virtual void Print() {
        cout << "---------------------------------------------------" << "\n";
        cout << "Superstring: " << endl;
        cout << "\t" << this->ssp << endl;
        cout << "---------------------------------------------------" << "\n";
    }

    virtual void Elapsed() {
        cout << this->elapsed.count() << endl;
    }

    virtual void Check() {
        if (!this->IsSuperStringValid()) {
            cerr << "Super string is not valid" << endl;
        }
    }
};

class NodeHelper : public NodeSspSolver {
  private:
    int* overlaps;
    int entriesSize;
    int loadIndex;
    int loadSize;
    bool execStop;

    chrono::duration<double> elapsed;

  public:
    NodeHelper(int rank, int commSize) : NodeSspSolver(rank, commSize), execStop(0) {}

    virtual ~NodeHelper() { delete[] overlaps; }

    virtual int Init() {
        Msg message;
        MPI_Status status;
        int count;

        MPI_Bcast(&message, 1, this->msgType, HEAD_NODE_ID, MPI_COMM_WORLD);
        if (message.msgType == EndExec) {
            this->execStop = true;
            return 0;
        } else if (message.msgType == InformSize) {
            this->entriesSize = message.sizeOfEntries;

            int div = this->entriesSize / this->globalCommSize;
            this->loadIndex = globalCommRank * div;
        }

        MPI_Probe(HEAD_NODE_ID, TAG_ARR, MPI_COMM_WORLD, &status);
        MPI_Get_count(&status, MPI_INT, &count);
        this->loadSize = count / this->entriesSize;

        this->overlaps = new int[count];
        if (MPI_Recv(overlaps, count, MPI_INT, HEAD_NODE_ID, TAG_ARR, MPI_COMM_WORLD, MPI_STATUS_IGNORE)) {
            cerr << "Helper " << globalCommRank << " failed to receive load" << endl;
            return 1;
        }

        return 0;
    }

    virtual int Solve() {
        if (this->execStop) {
            cerr << "Helper " << this->globalCommRank << " exiting Solve" << endl;
            return 0;
        }

        int div = this->entriesSize / this->globalCommSize;
        int remainingEntriesHelper = this->loadSize;
        int remainingEntries = this->entriesSize;

        Msg reduceSendMsg;
        Msg reduceRecvMsg;

        auto start = chrono::high_resolution_clock::now();

        int* stringOfRow = new int[entriesSize];
        int* rowOfString = new int[entriesSize];
        int* stringOfCol = new int[entriesSize];
        int* colOfString = new int[entriesSize];
        int* invalidRows = new int[this->loadSize];

        for (int i = 0; i < entriesSize; i++) {
            stringOfRow[i] = i;
            rowOfString[i] = i;
            stringOfCol[i] = i;
            colOfString[i] = i;
        }
        for (int i = 0; i < loadSize; i++) {
            invalidRows[i] = MATRIX_VALID;
        }

        for (; remainingEntries > 1; remainingEntries--) {
            MatrixMaxValue max;
            max = FindMtxMaxSeq(overlaps, loadSize, entriesSize, invalidRows);

            reduceSendMsg.SetMax(max);
            reduceSendMsg.rank = this->globalCommRank;
            reduceSendMsg.msgType = Reduce;

            MPI_Allreduce(&reduceSendMsg, &reduceRecvMsg, 1, msgType, this->msgReduceOp, MPI_COMM_WORLD);
            max = reduceRecvMsg.GetMax();
            max.row += reduceRecvMsg.rank * div;

            if (remainingEntriesHelper >= 1) {
                int posOfConcat = stringOfRow[max.row];

                int rowToChange = rowOfString[stringOfCol[max.col]];
                int colToChange = colOfString[stringOfRow[max.row]];
                int rowToRemove = max.row;
                int colToRemove = max.col;

                stringOfRow[rowToChange] = posOfConcat;
                stringOfCol[colToChange] = posOfConcat;
                rowOfString[posOfConcat] = rowToChange;
                colOfString[posOfConcat] = colToChange;
                stringOfRow[rowToRemove] = MATRIX_INVALID;
                stringOfCol[colToRemove] = MATRIX_INVALID;

                int rowToRemoveInNode = rowToRemove % div;
                int sourceRowToRemove = rowToRemove / div;

                if (sourceRowToRemove == globalCommSize) {
                    sourceRowToRemove -= 1;
                    rowToRemoveInNode = max.row - (sourceRowToRemove * div);
                }

                /* invalidating column 'col' */
                for (int i = 0; i < loadSize; i++) {
                    pos(overlaps, i, colToRemove, entriesSize) = MATRIX_INVALID;
                }
                /* invalidating row 'row' */
                if (sourceRowToRemove == globalCommRank) {
                    remainingEntriesHelper--;
                    invalidRows[rowToRemoveInNode] = MATRIX_INVALID;
                }

                int sourceConcatRow = rowOfString[posOfConcat] / div;
                int concatRowInNode = rowOfString[posOfConcat] % div;
                int concatColInNode = colOfString[posOfConcat];

                if (sourceConcatRow == globalCommSize) {
                    sourceConcatRow -= 1;
                    concatRowInNode = max.row - (sourceConcatRow * div);
                }

                if (sourceConcatRow == globalCommRank) {
                    pos(overlaps, concatRowInNode, concatColInNode, entriesSize) = MATRIX_INVALID;
                }
            }
        }

        auto end = chrono::high_resolution_clock::now();
        this->elapsed = end - start;

        delete[] stringOfCol;
        delete[] colOfString;
        delete[] stringOfRow;
        delete[] rowOfString;
        delete[] invalidRows;

        return 0;
    }

    virtual void Elapsed() {
        cout << this->elapsed.count() << endl;
    }
};

int main(int argc, char* argv[]) {
    if (MPI_Init(&argc, &argv)) {
        // cerr << "MPI init failed" << endl;
        return 1;
    }

    int globalRank;
    int commSize;

    if (MPI_Comm_rank(MPI_COMM_WORLD, &globalRank)) {
        // cerr << "Failed to retrieve mpi rank" << endl;
        return 1;
    }
    if (MPI_Comm_size(MPI_COMM_WORLD, &commSize)) {
        // cerr << "Failed to get comm size" << endl;
        return 1;
    }

    if (globalRank == HEAD_NODE_ID) {
        NodeHead head(globalRank, commSize);
        head.Init();
        head.Solve();
        head.Check();
        // head.Print();
        head.Elapsed();
    } else {
        NodeHelper helper(globalRank, commSize);
        helper.Init();
        helper.Solve();
        // helper.Elapsed();
    }

    if (MPI_Finalize()) {
        // cerr << "MPI Finalize failed" << endl;
        return 1;
    }

    return 0;
}
