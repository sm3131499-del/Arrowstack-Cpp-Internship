#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <regex>
#include <algorithm>
#include <cctype>

using namespace std;

class TextIndexer {
    vector<string> lines;
    unordered_map<string, vector<int>> index;

    string normalize(string word) {
        string result;
        for (unsigned char c : word) {
            if (isalnum(c))
                result += static_cast<char>(tolower(c));
        }
        return result;
    }

public:
    bool loadFile(const string& filename) {
        ifstream file(filename);

        if (!file.is_open()) {
            cout << "Error: Cannot open file.\n";
            return false;
        }

        lines.clear();
        index.clear();

        string line;
        while (getline(file, line)) {
            lines.push_back(line);
            int lineNumber = static_cast<int>(lines.size());

            istringstream stream(line);
            string word;

            while (stream >> word) {
                word = normalize(word);
                if (word.empty()) continue;

                auto& positions = index[word];
                if (positions.empty() ||
                    positions.back() != lineNumber) {
                    positions.push_back(lineNumber);
                }
            }
        }

        if (file.bad()) {
            cout << "Error: File reading failed.\n";
            lines.clear();
            index.clear();
            return false;
        }

        cout << "File loaded successfully.\n";
        cout << "Total lines: " << lines.size() << "\n";
        cout << "Unique words: " << index.size() << "\n";
        return true;
    }

    void searchWord(const string& query) {
        string word = normalize(query);
        auto it = index.find(word);

        if (it == index.end()) {
            cout << "No match found.\n";
            return;
        }

        cout << "Found on lines:\n";
        for (int number : it->second) {
            cout << number << ": "
                 << lines[number - 1] << "\n";
        }
    }

    void searchRegex(const string& pattern) {
        try {
            regex expression(pattern);
            bool found = false;

            for (size_t i = 0; i < lines.size(); i++) {
                if (regex_search(lines[i], expression)) {
                    cout << i + 1 << ": " << lines[i] << "\n";
                    found = true;
                }
            }

            if (!found)
                cout << "No match found.\n";
        } catch (const regex_error&) {
            cout << "Error: Invalid regex pattern.\n";
        }
    }
};

int main() {
    TextIndexer indexer;
    string filename, query;
    int choice;

    cout << "Enter text file name: ";
    getline(cin, filename);

    if (!indexer.loadFile(filename))
        return 1;

    while (true) {
        cout << "\n--- Text Search Utility ---\n";
        cout << "1. Word Search\n";
        cout << "2. Regex Search\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";

        string input;
        if (!getline(cin, input)) break;

        try {
            size_t pos;
            choice = stoi(input, &pos);
            if (pos != input.size()) throw invalid_argument("choice");
        } catch (const exception&) {
            cout << "Invalid choice.\n";
            continue;
        }

        if (choice == 3) break;

        if (choice == 1) {
            cout << "Enter word: ";
            getline(cin, query);
            indexer.searchWord(query);
        } else if (choice == 2) {
            cout << "Enter regex pattern: ";
            getline(cin, query);
            indexer.searchRegex(query);
        } else {
            cout << "Invalid choice.\n";
        }
    }

    cout << "Program exited.\n";
    return 0;
}