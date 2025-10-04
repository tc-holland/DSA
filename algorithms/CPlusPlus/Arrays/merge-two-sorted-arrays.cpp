#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>
#include <string>

using namespace std;

vector<int> parseVector(const string& line) {
    vector<int> result;
    istringstream iss(line);
    int num;
    while (iss >> num) {
        result.push_back(num);
    }
    if (!iss.eof()) {
        throw runtime_error("Invalid input: non-integer detected.");
    }
    return result;
}

int main() {
    vector<int> v1;
    vector<int> v2;

    try {
        string inputV1, inputV2;
        cout << "Insert first sorted vector of integers separated by spaces (Ex: -1 4 5 5 10): ";
        getline(cin, inputV1);

        cout << "Insert second sorted vector of integers separated by spaces (Ex: -1 4 5 5 10): ";
        getline(cin, inputV2);

        v1 = parseVector(inputV1);
        v2 = parseVector(inputV2);
    }
    catch (const exception& e) {
        cout << e.what() << endl;
        return 1;
    }

    vector<vector<int>> vResult1;
    vector<vector<int>> vResult2;

    // Create intermediate vector 1
    int resultIncrement = 0;
    for (int i = 0; i < v1.size(); i++) {
        // If first entry, initialize first nested vector
        if (i == 0) {
            vResult1.push_back({v1[i]});
            resultIncrement++;
        }
            // If not first entry, check if entry already exists in vResult1
        else if (v1[i] == vResult1[resultIncrement-1][0]) {
            vResult1[resultIncrement-1].push_back(v1[i]);
        }
            // If not in vResult1, add new entry and increment
        else {
            vResult1.push_back({v1[i]});
            resultIncrement++;
        }
    }

    // Create intermediate vector 2
    resultIncrement = 0;
    for (int i = 0; i < v2.size(); i++) {
        // If first entry, initialize first nested vector
        if (i == 0) {
            vResult2.push_back({v2[i]});
            resultIncrement++;
        }
            // If not first entry, check if entry already exists in vResult2
        else if (v2[i] == vResult2[resultIncrement-1][0]) {
            vResult2[resultIncrement-1].push_back(v2[i]);
        }
            // If not in vResult2, add new entry and increment
        else {
            vResult2.push_back({v2[i]});
            resultIncrement++;
        }
    }

    // Create merged vector
    vector<vector<int>> vMerged;
    merge(vResult1.begin(), vResult1.end(),
          vResult2.begin(), vResult2.end(),
          back_inserter(vMerged));

    // Filter vectors
    vector<vector<int>> vFiltered;
    for (auto it = vMerged.begin();it != vMerged.end();) {
        auto nextIt = next(it);
        // If not last element and entries match
        if (nextIt != vMerged.end() && (*it)[0] == (*nextIt)[0]) {
            // Check which is smaller
            if ((*it).size() <= (*nextIt).size()) {
                vFiltered.push_back(*it);
            }
            else {
                vFiltered.push_back(*nextIt);
            }
            it = next(nextIt);
        }
        else {
            // If not a duplicate element and last element
            vFiltered.push_back((*it));
            ++it;
        }
    }

    // Print vFiltered
    cout << "Merged Vector: ";
    for (int i = 0;i < vFiltered.size();i++) {
        for (int j = 0;j < vFiltered[i].size();j++) {
            cout << vFiltered[i][j] << " ";
        }
    }

    return 0;
}
