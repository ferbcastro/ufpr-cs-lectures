#include <cstring>
#include <iomanip>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>
#include <chrono>

/**
 * @file ssp_sequencial.cpp
 * @brief Implementation of greedy solution to shortest super string.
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
        this->pool = (int *)(::operator new[](poolSize * sizeof(int), 
              std::align_val_t(CACHE_LINE_SIZE)));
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
        
        for (int i = 0; i < this->inputSize; i++) {
            for (int j = 0; j < this->remainingEntries; ++j) {
                if (j == i) {
                    this->overlaps[i][i] = MATRIX_INVALID;
                } else {
                    this->overlaps[i][j] = CalculateOverlap(this->entries[i], this->entries[j]);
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
        if (this->overlaps) {
            ::operator delete[](this->pool, std::align_val_t(CACHE_LINE_SIZE));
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

        double time = 0.0;
        
        {
        auto st = chrono::high_resolution_clock::now();
        /* matriz em que a posicao [row][col] representa overlap de entries[row]
         * com entries[col] */
        if (this->CreateOverlapMatrix()) {
            cout << "Failed to create overlap matrix" << "\n";
            return 1;
        }
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double> elapsed = end - st;
        time += elapsed.count();
        }

        {
        auto st = chrono::high_resolution_clock::now();
        /* preencher matriz com valores conhecidos para evitar recalcular */
        if (this->FillOverlapMatrix()) {
            cout << "Failed to fill overlap matrix" << "\n";
            return 1;
        }
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double> elapsed = end - st;
        time += elapsed.count();
        }

        string concat;
        MatrixMaxValue maxElem;
        int row;
        int col;

        while (this->remainingEntries > 1) {
            /* encontrar maior overlap da matriz */
            {
            auto st = chrono::high_resolution_clock::now();
            maxElem = FindMtxMaxSeq(this->overlaps, 0, 0, this->remainingEntries, this->remainingEntries);
            auto end = chrono::high_resolution_clock::now();
            chrono::duration<double> elapsed = end - st;
            time += elapsed.count();
            }

            row = maxElem.row;
            col = maxElem.col;

            /* salvar concatenacao em entries[col] */
            concat = this->entries[row] + this->entries[col].substr(maxElem.val);
            this->entries[col] = concat;
            this->entries[row] = this->entries[remainingEntries - 1];
            this->overlaps[row] = this->overlaps[remainingEntries - 1];

            --this->remainingEntries;
            
            {
            auto st = chrono::high_resolution_clock::now();
            /* preencher linha e coluna 'col' com novos valores de overlap */
            for (int j = 0; j < this->remainingEntries; ++j) {
                this->overlaps[col][j] = CalculateOverlap(this->entries[col], this->entries[j]);
                this->overlaps[j][col] = CalculateOverlap(this->entries[j], this->entries[col]);
                if (j != col) this->overlaps[j][row] = this->overlaps[j][remainingEntries];
            }
            auto end = chrono::high_resolution_clock::now();
            chrono::duration<double> elapsed = end - st;
            time += elapsed.count();
            }

            this->overlaps[row][row] = MATRIX_INVALID;
            this->overlaps[col][col] = MATRIX_INVALID;
        }

        cout << time << endl;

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

int main() {
    SspSolver sspSolver;

    sspSolver.GetUserInput();
    sspSolver.Solve();
    if (sspSolver.CheckSuperString()) return 1;;

    return 0;
}
