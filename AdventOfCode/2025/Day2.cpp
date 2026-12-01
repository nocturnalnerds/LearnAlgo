#include <iostream>
#include <map>
#include <cmath>

#define ll long long
ll totalSum = 0;

bool isInvalidPart2Shortcut(ll num) {
    std::string s = std::to_string(num);
    std::string doubled = s + s;
    std::string target = doubled.substr(1, doubled.length() - 2);
    
    return target.find(s) != std::string::npos;
}

int main(){
    FILE *fp = fopen("input.txt", "r");
    if (!fp) return 1;

    ll id1, id2;
    while (fscanf(fp, "%lld-%lld,", &id1, &id2) == 2){
        for(ll i = id1; i <= id2; i++){
            if(isInvalidPart2Shortcut(i)){
                totalSum += i;
            }
        }
    }

    std::cout << "\n";   
    std::cout << "Result: " << totalSum << std::endl;
    fclose(fp);
    return 0;
}