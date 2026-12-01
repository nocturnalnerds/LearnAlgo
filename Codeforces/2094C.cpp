#include <iostream>
#include <queue>
#include <cstring>
using namespace std;


int main(){
    int tc;
    cin >> tc;
    while(tc--){
        int n;
        cin >> n;
        int sz = 2 * n;
        bool vis[sz+1];
        int ans[sz+1];
        memset(vis,false,sizeof(vis));
        memset(ans,0,sizeof(ans));
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                int x;
                cin >> x;
                ans[i+j] = x;
                vis[x] = true;
            }
        }
        for (int i = 1; i <= 2 * n; i++) {
            if (ans[i] != 0) cout << ans[i] << " ";
            else {
                for (int j = 1; j <= n * 2; j++) {
                    if (!vis[j]) {
                        vis[j] = true;
                        cout << j << " ";
                        break;
                    }
                }
            }
        }
        cout << "\n";
    }
    return 0;
}