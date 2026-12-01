#include <iostream>
#include <vector>
#include <cstring>
#include <map>

using namespace std;

int main(){
    int tc;
    cin >> tc;
    while(tc--){
        int n,k;
        cin >> n >> k;
        if(k < n){
            std::cout << "-1\n";
            continue;
        }
        vector<vector<int>> arr = vector<vector<int>>(n+1, std::vector<int>(n+1,-1));
        int it = 1;
        for(int i=0;i<n;i++){
            arr[i][i] = it++;
        }
        if(k > n){
            arr[n-1][n-1] = k;
            arr[0][1] = n;
        }
        int init = n*n;
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(arr[i][j] != -1) continue;
                if(init == std::max(n,k)) init--;
                arr[i][j] = init--;
            }
        }
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                cout << arr[i][j] << " ";
            }
            cout << '\n';
        }
    }
    return 0;
}