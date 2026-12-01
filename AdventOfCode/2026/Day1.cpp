#include <iostream>
#include <queue>
#include <fstream>
#include <map>

int main(int argc, char **argv){
    std::map<int,int> mp;
    std::ifstream file("input.txt");
    if(!file.is_open()){
        std::cerr << "Failed to open file\n";
        return 1;
    }

    int input;
    while (file >> input) {
        ++mp[input];
    }

    std::vector<std::pair<int,int>> v(mp.begin(), mp.end());
    if(argc == 2){
        const std::string mode = argv[1];
        if(mode == "v1"){
            std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
                if (a.second != b.second) return a.second > b.second;
                return a.first > b.first;
            }); 
        }else if(mode == "v2"){
            std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
                if (a.second != b.second) return a.second < b.second;
                return a.first < b.first;
            }); 
        }
    }else{
        std::cerr << "Wrong param\n";
        return 10;
    }
    

    long long int pro = 1;

    for (std::size_t i = 0; i < v.size() && i < 3; ++i) {
        pro *= static_cast<long long int>(v[i].first);
    }

    std::cout << pro << '\n';

    return 0;
}