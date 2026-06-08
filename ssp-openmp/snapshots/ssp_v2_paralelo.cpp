#include <cstring>
#include <iomanip>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

/**
 * @file ssp_sequencial_v2.cpp
 * @brief
 * @details
 */

const int PRINT_STR_MAX = 10;
const int MATRIX_INVALID = -1;
const int MTX_SIZE_MIN_REC = 16;
const int CACHE_LINE_SIZE = 64;

using namespace std;

struct MatrixMaxValue {
    int row;
    int col;
    int val;
};

MatrixMaxValue FindMtxMaxSeq(int** matrix, int offRows, int offCols, int rows, int cols) {
    MatrixMaxValue max;

    max.val = matrix[0][0];
    max.col = 0;
    max.row = 0;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (matrix[i + offRows][j + offCols] > max.val) {
                max.val = matrix[i + offRows][j + offCols];
                max.row = i + offRows;
                max.col = j + offCols;
            }
        }
    }

    return max;
}

MatrixMaxValue FindMtxMaxRec(int** matrix, int offRows, int offCols, int rows, int cols) {
    MatrixMaxValue max[4];

    if (rows < MTX_SIZE_MIN_REC) {
        return FindMtxMaxSeq(matrix, offRows, offCols, rows, cols);
    }

    int rowsHalf1 = rows / 2;
    int rowsHalf2 = rows - rowsHalf1;
    int colsHalf1 = cols / 2;
    int colsHalf2 = cols - colsHalf1;

    #pragma omp task shared(max)
    max[0] = FindMtxMaxRec(matrix, 0, 0, rowsHalf1, colsHalf1);
    #pragma omp task shared(max)
    max[1] = FindMtxMaxRec(matrix, 0, colsHalf1, rowsHalf1, colsHalf2);
    #pragma omp task shared(max)
    max[2] = FindMtxMaxRec(matrix, rowsHalf1, 0, rowsHalf2, colsHalf1);
    #pragma omp task shared(max)
    max[3] = FindMtxMaxRec(matrix, rowsHalf1, colsHalf1, rowsHalf2, colsHalf2);

    #pragma omp taskwait
    for (int i = 1; i < 4; ++i) {
        if (max[i].val > max[0].val) {
            max[0] = max[i];
        }
    }

    return max[0];
}

MatrixMaxValue FindMtxMax(int** matrix, int dimension) {
    MatrixMaxValue max[4];

    int dimHalf1 = dimension / 2;
    int dimHalf2 = dimension - dimHalf1;

    #pragma omp parallel
    {
    #pragma omp sections
    {
        #pragma omp section
        max[0] = FindMtxMaxSeq(matrix, 0, 0, dimHalf1, dimHalf1);
        #pragma omp section
        max[1] = FindMtxMaxSeq(matrix, 0, dimHalf1, dimHalf1, dimHalf2);
        #pragma omp section
        max[2] = FindMtxMaxSeq(matrix, dimHalf1, 0, dimHalf2, dimHalf1);
        #pragma omp section
        max[3] = FindMtxMaxSeq(matrix, dimHalf1, dimHalf1, dimHalf2, dimHalf2);
    }
    }

    for (int i = 1; i < 4; ++i) {
        if (max[i].val > max[0].val) {
            max[0] = max[i];
        }
    }

    return max[0];
}

int CalculateOverlap(const string& str1, const string& str2) {
    int overlap = 0;
    for (int i = 0, j = 0; i < str1.size(); ++i) {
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

class SspSolver {
  private:
    vector<string> entries;
    vector<string> inputStrings;
    int** overlaps; /**<Overlap matrix. */
    int* pool;
    int inputSize;
    int remainingEntries;

    inline int CheckAlloc(void* ptr, string inst) {
        if (ptr == NULL) {
            cout << "Failed to alloc " << inst << "\n";
            return 1;
        }
        return 0;
    }
    inline int UserInputZeroEntries(int inputSize) {
        if (inputSize > 0) {
            return 0;
        }
        cout << "" << "\n";
        return 1;
    }
    inline int UserInputSingleEntry(int inputSize) {
        if (inputSize > 1) {
            return 0;
        }
        string entry;
        cin >> entry;
        cout << entry << "\n";
        return 1;
    }
    inline void PrintOverlapMatrix() {
        if (this->overlaps == NULL) {
            return;
        }

        cout << "---------------------------------------------------" << "\n";
        cout << "Overlaps: " << endl;
        for (int i = 0; i < this->remainingEntries; ++i) {
            cout << "\t";
            for (int j = 0; j < this->remainingEntries; ++j) {
                if (j >= PRINT_STR_MAX) {
                    cout << "(...)";
                    break;
                }
                cout << setw(3) << this->overlaps[i][j] << " ";
            }
            if (i >= PRINT_STR_MAX) {
                cout << endl << "\t  (...)" << endl;
                break;
            }
            cout << endl;
        }
        cout << "---------------------------------------------------" << "\n\n";
    }

    /**
     * @brief Allocate overlap matrix using a memory allocation pool.
     */
    int CreateOverlapMatrix() {
        if (this->inputSize == 0) {
            cout << "Invalid number of entries" << "\n";
            return 1;
        }

        /* i hope it fits in memory */
        this->overlaps = new int*[this->inputSize];
        if (this->CheckAlloc(this->overlaps, "int matrix [1]")) {
            return 1;
        }

        long poolSize = this->inputSize * this->inputSize;
        this->pool = static_cast<int *>(::operator new[](poolSize * sizeof(int), std::align_val_t(CACHE_LINE_SIZE)));
        if (this->CheckAlloc(this->overlaps, "int matrix [2]")) {
            return 1;
        }
        cout << "Pool pointer: " << this->pool << endl;
        for (int i = 0; i < this->inputSize; i++) {
            this->overlaps[i] = this->pool + i * this->inputSize;
        }

        return 0;
    }
    int FillOverlapMatrix() {
        if (this->overlaps == NULL) {
            cout << "Invalid overlap matrix" << "\n";
            return 1;
        }

        #pragma omp for schedule(auto)
        for (int i = 0; i < this->inputSize; i++) {
            this->FillRowOverlapMatrix(i);
        }

        return 0;
    }
    void FillRowOverlapMatrix(int row) {
        for (int j = 0; j < this->remainingEntries; ++j) {
            if (j == row) {
                this->overlaps[row][row] = MATRIX_INVALID;
            } else {
                this->overlaps[row][j] = CalculateOverlap(this->entries[row], this->entries[j]);
            }
        }
    }
    void FillColOverlapMatrix(int col) {
        for (int i = 0; i < this->remainingEntries; ++i) {
            if (i == col) {
                this->overlaps[col][col] = MATRIX_INVALID;
            } else {
                this->overlaps[i][col] = CalculateOverlap(this->entries[i], this->entries[col]);
            }
        }
    }
    int IsSuperStringValid() {
        string ssp = this->entries.front();
        for (string& s : this->inputStrings) {
            if (ssp.find(s) == string::npos) {
                return 0;
            }
        }

        return 1;
    }

  public:
    inline SspSolver() : entries(0), overlaps(0), inputSize(0) {}
    inline ~SspSolver() {
        if (this->overlaps) {
            delete[] pool;
            delete[] this->overlaps;
        }
    }

    void GetUserInput() {
        cin >> this->inputSize;

        if (this->UserInputZeroEntries(this->inputSize)) {
            return;
        }
        if (this->UserInputSingleEntry(this->inputSize)) {
            return;
        }

        string entry;
        for (int i = 0; i < this->inputSize; ++i) {
            cin >> entry;
            this->entries.push_back(entry);
            this->inputStrings.push_back(entry);
        }

        return;
    }

    void PrintUserInput() {
        cout << "---------------------------------------------------" << "\n";
        cout << "Number of entries: " << this->inputSize << "\n";
        cout << "Strings: " << "\n";
        int cont = 0;
        for (string& s : this->inputStrings) {
            cout << "\t" << s << "\n";
            cont++;
            if (cont >= PRINT_STR_MAX) {
                cout << "\t" << "(...)" << "\n";
                break;
            }
        }
        cout << "---------------------------------------------------" << "\n\n";
    }

    int Solve() {
        this->remainingEntries = this->inputSize;

        int failed = 0;

        if (this->CreateOverlapMatrix()) {
            cout << "Failed to create overlap matrix" << "\n";
            return 1;
        }

        #pragma omp parallel shared(failed)
        {

        if (this->FillOverlapMatrix()) {
            #pragma omp single
            cout << "Failed to fill overlap matrix" << "\n";
            failed = 1;
            #pragma omp cancel parallel
        }

        }

        if (failed) {
            return 1;
        }

        string concat;
        MatrixMaxValue maxElem;
        int row;
        int col;

        while (this->remainingEntries > 1) {
            maxElem = FindMtxMax(this->overlaps, this->remainingEntries);
            row = maxElem.row;
            col = maxElem.col;

            concat = this->entries[row] + this->entries[col].substr(maxElem.val);

            this->entries[col] = concat;
            this->FillRowOverlapMatrix(col);
            this->FillColOverlapMatrix(col);

            swap(this->entries[row], this->entries[remainingEntries - 1]);
            swap(this->overlaps[row], this->overlaps[remainingEntries - 1]);
            for (int i = 0; i < this->remainingEntries; ++i) {
                this->overlaps[i][row] = this->overlaps[i][remainingEntries - 1];
            }

            this->overlaps[row][row] = MATRIX_INVALID;

            --this->remainingEntries;
        }

        return 0;
    }

    void PrintSuperString() {
        cout << "---------------------------------------------------" << "\n";
        cout << "Superstring: " << endl;
        cout << "\t" << entries.front() << endl;
        cout << "---------------------------------------------------" << "\n";
    }

    void CheckSuperString() {
        if (!this->IsSuperStringValid()) {
            cout << "Invalid super string" << endl;
        }
    }
};

int main() {
    SspSolver sspSolver;

    sspSolver.GetUserInput();
    sspSolver.Solve();
    sspSolver.CheckSuperString();

    return 0;
}