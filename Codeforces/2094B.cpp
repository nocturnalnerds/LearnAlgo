#include <iostream>

using namespace std;

int main(){
    int tc;
    cin >> tc;
    while(tc--){
        int n,m,l,r;
        cin >> n >> m >> l >> r;
        int left = 0;
        int right = 0;
        right = (r > m) ? m : r;
        if(right == m) {
            cout << left << " " << right << endl;
        }else{
            m -= r;
            left = -m;
            cout << left << " " << right << endl;
        }
    }
    return 0;
}