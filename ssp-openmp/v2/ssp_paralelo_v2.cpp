#include <omp.h>

#include <cstring>
#include <iomanip>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

/**
 * @file ssp_paralelo.cpp
 * @author Fernando de Barros Castro
 * @brief Implementation of greedy solution to shortest super string using
 * OpenMP to take advantage of the parallel potential.
 */

const int PRINT_STR_MAX = 10;
const int MATRIX_INVALID = -1;
const int CACHE_LINE_SIZE = 64;

using namespace std;

struct MatrixMaxValue {
    int row;
    int col;
    int val;
};

static MatrixMaxValue* maxArr = NULL;
static int numThreads = 0;

MatrixMaxValue FindMtxMaxSeq(int** matrix, int offRows, int offCols, int rows,
                             int cols) {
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

MatrixMaxValue FindMtxMax(int** matrix, int dimension) {
    if (dimension < numThreads) {
        return FindMtxMaxSeq(matrix, 0, 0, dimension, dimension);
    }

    int div = dimension / numThreads;
    int mod = dimension % numThreads;
    int rowOff = 0;

    for (int i = 0; i < numThreads; ++i) {
#pragma omp task
        maxArr[i] = FindMtxMaxSeq(matrix, rowOff, 0, div, dimension);
        rowOff += div;
    }
    if (mod != 0) {
        maxArr[numThreads] = FindMtxMaxSeq(matrix, rowOff, 0, mod, dimension);
    } else {
        maxArr[numThreads] = {-1, -1, -1};
    }

#pragma omp taskwait

    for (int i = 1; i <= numThreads; ++i) {
        if (maxArr[i].val > maxArr[0].val) {
            maxArr[0] = maxArr[i];
        }
    }

    return maxArr[0];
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

class SspSolver {
  private:
    vector<string> entries;
    vector<string> inputStrings;
    int** overlaps; /**<Overlap matrix. */
    int* pool;      /**<Memory pool>*/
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
        this->pool = (int*)(::operator new[](
            poolSize * sizeof(int), std::align_val_t(CACHE_LINE_SIZE)));
        if (this->CheckAlloc(this->overlaps, "int matrix [2]")) {
            return 1;
        }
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

#pragma omp parallel for collapse(2) schedule(auto)
        for (int i = 0; i < this->inputSize; i++) {
            for (int j = 0; j < this->remainingEntries; ++j) {
                if (j == i) {
                    this->overlaps[i][i] = MATRIX_INVALID;
                } else {
                    this->overlaps[i][j] =
                        CalculateOverlap(this->entries[i], this->entries[j]);
                }
            }
        }

        return 0;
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
        if (this->pool) {
            ::operator delete[](this->pool, std::align_val_t(CACHE_LINE_SIZE));
            this->pool = NULL;
        }
        if (this->overlaps) {
            delete[] this->overlaps;
            this->overlaps = NULL;
        }
        if (maxArr) {
            delete[] maxArr;
            maxArr = NULL;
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

        /* matriz em que a posicao [row][col] representa overlap de entries[row]
         * com entries[col] */
        if (this->CreateOverlapMatrix()) {
            cout << "Failed to create overlap matrix" << "\n";
            return 1;
        }

        /* preencher matriz com valores conhecidos para evitar recalcular */
        if (this->FillOverlapMatrix()) {
            cout << "Failed to fill overlap matrix" << "\n";
            return 1;
        }

        MatrixMaxValue maxElem;

#pragma omp parallel shared(maxElem)
        {
#pragma omp single
            {
                numThreads = omp_get_num_threads();
                maxArr = new MatrixMaxValue[numThreads + 1];
            }

            while (this->remainingEntries > 1) {
/* need this barrier to block one thread from dec remaingThreads bef the last
 * iteration ended in another thread */
#pragma omp barrier
#pragma omp single
                {
                    maxElem =
                        FindMtxMax(this->overlaps, this->remainingEntries);

                    /* salvar concatenacao em entries[col] */
                    this->entries[maxElem.col] =
                        this->entries[maxElem.row] +
                        this->entries[maxElem.col].substr(maxElem.val);
                    this->entries[maxElem.row] =
                        this->entries[this->remainingEntries - 1];
                    this->overlaps[maxElem.row] =
                        this->overlaps[this->remainingEntries - 1];

                    --this->remainingEntries;
                }  // omp single

/* preencher linha e coluna 'col' com novos valores de overlap */
#pragma omp for
                for (int j = 0; j < this->remainingEntries; ++j) {
                    this->overlaps[maxElem.col][j] = CalculateOverlap(
                        this->entries[maxElem.col], this->entries[j]);
                    this->overlaps[j][maxElem.col] = CalculateOverlap(
                        this->entries[j], this->entries[maxElem.col]);
                    if (j != maxElem.col)
                        this->overlaps[j][maxElem.row] =
                            this->overlaps[j][this->remainingEntries];
                }

#pragma omp single
                {
                    this->overlaps[maxElem.row][maxElem.row] = MATRIX_INVALID;
                    this->overlaps[maxElem.col][maxElem.col] = MATRIX_INVALID;
                }  // omp single
            }
        }  // omp parallel

        return 0;
    }

    void PrintSuperString() {
        cout << "---------------------------------------------------" << "\n";
        cout << "Superstring: " << endl;
        cout << "\t" << entries.front() << endl;
        cout << "---------------------------------------------------" << "\n";
    }

    int CheckSuperString() {
        if (!this->IsSuperStringValid()) {
            cout << "Invalid super string" << endl;
            return 1;
        }
        return 0;
    }
};

int main(int argc, char* argv[]) {
    SspSolver sspSolver;

    if (argc > 1) {
        omp_set_num_threads(stoi(argv[1]));
    }

    sspSolver.GetUserInput();
    double start = omp_get_wtime();
    sspSolver.Solve();
    double end = omp_get_wtime();
    if (sspSolver.CheckSuperString()) {
        return 1;
    }
    /* sspSolver.PrintSuperString(); */

    cout << end - start << endl;

    return 0;
}
