#include <iostream>
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;
using ull = unsigned long long;

vector<pair<ull, ull>> intervals;

ull countRanges() {
    ull cnt = 0;
    ull prevR = 0;
    bool first = true;

    for (auto &[l, r] : intervals) {
        if (first) {
            cnt += (r - l + 1);
            prevR = r;
            first = false;
        }else if (l > prevR) {
            cnt += (r - l + 1);
            prevR = r;
        }else if (r > prevR) {
            // Partial overlap
            cnt += (r - prevR);
            prevR = r;
        }
    }
    return cnt;
}

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        perror("Failed to open file");
        return 1;
    }

    ull left, right;
    while (fscanf(fp, "%llu-%llu", &left, &right) == 2) {
        intervals.push_back({left, right});
    }
    fclose(fp);

    sort(intervals.begin(), intervals.end());

    cout << "Total covered numbers: " << countRanges() << '\n';
    return 0;
}
