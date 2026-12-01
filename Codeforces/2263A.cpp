#include <iostream>
#include <vector>
#include <cstring>
#include <map>

using namespace std;
int main(int argc, char **argv){
    int tc;
    cin >> tc;
    while(tc--){
        int n;
        cin >> n;
        int flag_1 = 0, flag_0 = 0;
        for(int i=0;i<n;i++){
            int x;
            cin >> x;
            if(x == 1) flag_1++;
            else flag_0++;
        }
        if(flag_1 >= flag_0) std::cout << "Bessie\n";
        else std::cout << "Elsie\n";
    }
    return 0;
}