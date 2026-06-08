#include <iostream>
#include <ostream>
#include <string>
#include <vector>

#include <omp.h>

using namespace std;

struct OverlapT {
    int overlap;
    int indexString1;
    int indexString2;
};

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

int UserInputZeroEntries(int numberOfEntries) {
    if (numberOfEntries > 0) {
        return 0;
    }
    cout << "" << endl;
    return 1;
}
int UserInputSingleEntry(int numberOfEntries) {
    if (numberOfEntries > 1) {
        return 0;
    }
    string entry;
    cin >> entry;
    cout << entry << endl;
    return 1;
}

OverlapT GetGreatestOverlap(vector<string>& entries) {
    OverlapT overlapMax = {0, 0, 1};
    int overlapTmp = 0;

    #pragma omp parallel shared(entries, overlapMax)
    {

    #pragma omp for collapse(2)
    for (int indexStr1 = 0; indexStr1 < entries.size(); ++indexStr1) {
        for (int indexStr2 = 0; indexStr2 < entries.size(); ++indexStr2) {
            if (indexStr1 == indexStr2) {
                continue;
            }

            overlapTmp =
                CalculateOverlap(entries[indexStr1], entries[indexStr2]);

            if (overlapTmp > overlapMax.overlap) {
                #pragma omp critical
                {

                overlapMax.overlap = overlapTmp;
                overlapMax.indexString1 = indexStr1;
                overlapMax.indexString2 = indexStr2;

                }
            }
        }
    }

    }

    return overlapMax;
}

int main() {
    vector<string> entries;

    int numberOfEntries = 0;
    cin >> numberOfEntries;

    if (UserInputZeroEntries(numberOfEntries)) {
        return 0;
    }
    if (UserInputSingleEntry(numberOfEntries)) {
        return 0;
    }

    string entry;
    for (; numberOfEntries; numberOfEntries--) {
        cin >> entry;
        entries.push_back(entry);
    }

    OverlapT overlapMax;
    string concatenation;
    do {
        overlapMax = GetGreatestOverlap(entries);
        concatenation =
            entries[overlapMax.indexString1] +
            entries[overlapMax.indexString2].substr(overlapMax.overlap);

        entries.push_back(concatenation);
        swap(entries.back(), entries[overlapMax.indexString1]);
        entries.pop_back(); /* remove str1 */
        swap(entries.back(), entries[overlapMax.indexString2]);
        entries.pop_back(); /* remove str2 */
    } while (entries.size() > 1);

    /* superstring */
    cout << *entries.begin() << endl;

    return 0;
}