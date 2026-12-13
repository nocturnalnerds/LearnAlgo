#include <iostream>
#include <queue>
#include <fstream>
#include <map>

std::size_t n,m;

// brute force solution, shit as fuck but whatever. I'm doing this on 5% brain capacity and 0 sleep
// i only ate rice and Kuah bakso solving this. Those MSG high really do hit
int isSquare(std::vector<std::string> &maps, std::size_t i, std::size_t j){
    int count = 0;
    // std::cout << "new instance\n";
    // check perfect square wo rotation
    for(std::size_t r=i+1,c=j+1;r < n && c < m; r++,c++){
        if(maps[i][c] == '#' && maps[r][j] == '#' && maps[r][c] == '#') {
            // std::cout << r << " " << c << " " << i << " " << j << '\n';
            count++;
        }
    }

    // // check with rotation
    // int k = 0;
    // for(std::size_t r=i;r<n;r++){
    //     for(std::size_t c=j+1+k;c<m;c++){
    //         if(r+c >= n || j-c < 0) continue;
    //         if(maps[i][c] == '#' && maps[r+c][j-c] == '#' && maps[r+c][j-c] == '#') { 
    //             std::cout << r << " " << c << " " << i << " " << j << '\n';
    //             count++; 
    //         }
    //     }
    //     k++;
    // }
    return count;
}

int isSquare2(const std::vector<std::string>& maps, std::size_t i, std::size_t j) {
    int count = 0;

    // dfs anjing
    for (size_t r = i; r < n; r++) {
        for (size_t c = j + 1; c < m; c++) {
            if (maps[r][c] != '#') continue;

            int dr = r - i;
            int dc = c - j;

            // Left corner
            int r3 = i + dc;
            int c3 = j - dr;

            // Bottom corner
            int r4 = r + dc;
            int c4 = c - dr;

            if (r3 >= 0 && r3 < n && c3 >= 0 && c3 < m &&
                r4 >= 0 && r4 < n && c4 >= 0 && c4 < m) {
                if (maps[r3][c3] == '#' && maps[r4][c4] == '#') {
                    count++;
                }
            }
        }
    }
    return count;
}

int main(int argc, char **argv){
    std::vector<std::string> maps;
    std::ifstream file("input.txt");
    if(!file.is_open()){
        std::cerr << "Failed to open file\n";
        return 1;
    }

    std::string input;
    while (file >> input) {
        maps.push_back(input);
    }

    int count = 0;

    n = maps.size();
    m = maps[0].size();

    for(std::size_t i=0;i<n;i++){
        for(std::size_t j=0;j<m;j++){
            if(maps[i][j] == '#'){
                count += isSquare2(maps, i,j);
            }
        }
    }
    std::cout << count << '\n';
}



// .#..#
// .....
// .....
// .#..#
// .....

// 0,1
// 3,1
// 0,4

// Day 2 Jancok
// # . # # #
// . # # . #
// # # . # #
// . # . # .
// . # # . #