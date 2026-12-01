#include <iostream>
#include <fstream>
#include <math.h>
#include <algorithm>

long long int sum = 0;

//987654321111111

void getBiggest(std::string s){
    long long int maks = 0;
    long long int prevIndex = -1;
    for(long long int i=0;i<12;i++){
        long long int resMaks = -1;
        // std::cout << "DEBUG : ";
        // for(long long int j=prevIndex+1;j<s.length()-10+i;j++){
            
        //     std::cout << s[j] << " ";
        // }
        // std::cout << "\n";
        // std::cout << "BOUND : " << prevIndex+1 << " " << s.length() - 10 + i << "\n";
        for(long long int j=prevIndex+1;j<s.length()-11+i;j++){
            long long int res = s[j] - '0';
            long long int prev = (prevIndex != -1) ? s[prevIndex] - '0' : -1;
            // std::cout << "WTF" << res << " ";
            if(res > resMaks){
                // std::cout << "MASUK SINI APA : " << res << '\n';
                resMaks = res;
                prevIndex = j;
            }
        }
        maks = maks * 10 + resMaks;
    }
    // std::cout <<  s << ": " << maks << "\n";
    sum += maks;
}


int main(){
    std::ifstream inputFile("input.txt");

    if (!inputFile.is_open()) {
        std::cerr << "Error opening file filename.txt" << "\n";
        return 1;
    }

    std::string s;
    while (std::getline(inputFile, s)) {
        // std::cout << s.length() << "\n\n\n";
        getBiggest(s);
    }

    std::cout << sum << '\n';
    inputFile.close();
    return 0;
}