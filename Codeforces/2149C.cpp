#include <iostream>
#include <vector>
#include <algorithm>
#include <cstring>

#define ll long long int

using namespace std;

int main(){
    int tc;
    cin >> tc;
    while(tc--){
        int n,k;
        cin >> n >> k;
        int arr[n+1];
        bool flag[n+1];
        memset(flag,false,sizeof(flag));
        int count = 0;
        for(int i=0;i<n;i++){
            cin >> arr[i];
            if(arr[i] == k) count++;
            if(arr[i] < k) flag[i] = true;
        }
        int countk = 0;
        for(int i=0;i<k;i++) if(!flag[i]) countk++;
        cout << max(count,countk) << endl;
    }
    return 0;
}