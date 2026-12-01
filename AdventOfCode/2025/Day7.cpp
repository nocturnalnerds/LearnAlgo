#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <numeric>

using namespace std;

int main() {
    ifstream file("input.txt");
    if (!file.is_open()) {
        cerr << "Error: Could not open input.txt" << endl;
        return 1;
    }

    vector<string> grid;
    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            grid.push_back(line);
        }
    }
    file.close();

    if (grid.empty()) return 0;

    int n = grid.size();
    int m = grid[0].size();

    int start_col = -1;
    for (int j = 0; j < m; ++j) {
        if (grid[0][j] == 'S') {
            start_col = j;
            break;
        }
    }

    map<int, long long> current_timelines;
    current_timelines[start_col] = 1; 

    for (int r = 0; r < n; ++r) {
        map<int, long long> next_timelines;

        for (auto const& [col, count] : current_timelines) {
            if (grid[r][col] == '^') {
                if (col - 1 >= 0) {
                    next_timelines[col - 1] += count;
                }
                if (col + 1 < m) {
                    next_timelines[col + 1] += count;
                }
            } else {
                // Empty space '.' continues straight down
                next_timelines[col] += count;
            }
        }

        current_timelines = next_timelines;
    }

    long long total_timelines = 0;
    for (auto const& [col, count] : current_timelines) {
        total_timelines += count;
    }

    cout << "Total active timelines: " << total_timelines << endl;

    return 0;
}