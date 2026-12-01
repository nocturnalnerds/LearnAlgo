#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include <algorithm>


using namespace std;
int curr_ops = 1;
bool flag_switch = false;
int switchOps(char c){
    if(c == '0') return curr_ops;
    if(c == '+'){
        flag_switch = true;
        return 1;
    }
    else {
        flag_switch = true;
        return 2;
    }
}

int main(int argc, char **argv){
    ifstream file("input.txt");

    if (!file.is_open()) {
        cerr << "Failed to open file: input.txt" << endl;
        return 1;
    }

    // std::vector<std::string>> arr;
    std::vector<std::string> arr;
    int max_len = -1;
    for(int i=0;i<4;i++){
        string line;
        std::getline(file, line);
        arr.push_back(line);
    }
    std::string opLine;
    std::getline(file,opLine);

    for(auto i : arr){
        cout << i << "\n";
    }
    cout << opLine << "\n";

    unsigned long long int total = 0;
    unsigned long long int temp_res = 0;
    for(int i=0;i<arr[0].length();i++){
        curr_ops = switchOps(opLine[i]);
        if(flag_switch){
            std::cout << '\n';
            std::cout << temp_res << " ";
            std::cout << '\n';
            total += temp_res;
            flag_switch = false;
            temp_res = 0;
        }
        unsigned long long int digBuilder = 0;
        int k = 0;
        for(int it=3;it>=0;it--){
            cout << arr[it][i] << ' ';
            if(arr[it][i] == '0') continue;
            digBuilder += (arr[it][i] - '0') * pow(10,k);
            k++;
        }
        cout << "|";
        if(temp_res == 0) temp_res = digBuilder;
        else if(digBuilder != 0){
            if(curr_ops == 1) temp_res += digBuilder;
            else temp_res *= digBuilder;
        }
        cout << digBuilder << " " << temp_res << "\n";
        digBuilder = 0;
    }
    total += temp_res;
    std::cout << total << '\n'; 


    return 0;
}