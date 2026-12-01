#include <iostream>
#include <vector>

using namespace std;

int main(int argc, char **argv){
    string s;
    cin >> s;
    int length = -1;
    int curr = 0;
    char prev = '\0';
    for(size_t i = {0uz}; i < s.length(); i++){
        if(s[i] != prev){
            prev = s[i];
            length = std::max(curr, length);
            curr = 1;
        }else{
            curr++;
        }
    }
    length = std::max(curr, length);
    cout << length;
}