#include <stdio.h>
#include <iostream>
#include <algorithm>
#define ll long long int
int main(){

    std::string s;
    std::cin >> s;

    ll maks = -1;
    char curr = s[0];
    ll count = 1;
    for(int i=1;i<s.length();i++){
        if(s[i] != curr){
            maks = std::max(count, maks);
            count = 1;
            curr = s[i];
        }else{
            count++;
        }
    }
    maks = std::max(count, maks);
    std::cout << maks << std::endl;
    return 0;
}