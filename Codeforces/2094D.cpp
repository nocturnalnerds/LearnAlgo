#include <iostream>
#include <vector>
using namespace std;

#define pb push_back

int main(){
    int tc;
    cin >> tc;
    while(tc--){
        string p,s;
        cin >> p;
        cin >> s;
        if(s == p){
            cout << "YES\n";
            continue;
        }
        int l1,l2;
        l1 = p.length();
        l2 = s.length();
        if (l2 < l1 || l2 > 2 * l1 || p[0] != s[0]) {
            cout << "NO\n";
            continue;
        }
        vector<int> poss,posp;
        int count = 1;
        for(int i=1;i<l1;i++){
            if(p[i] != p[i-1]){
                posp.pb(count);
                count = 1;
            }else{
                ++count;
            }
        }
        posp.pb(count);

        count = 1;
        for(int i=1;i<l2;i++){
            if(s[i] != s[i-1]){
                poss.pb(count);
                count = 1;
            }else{
                ++count;
            }
        }
        poss.pb(count);

        if (posp.size() != poss.size()) {
            cout << "NO\n";
            continue;
        }

        int n = posp.size();

        int flag = 0;
        for(int i=0;i<n;i++){
            if(posp[i] > poss[i] || posp[i] * 2 < poss[i]){
                flag = 1;
                break;
            }
        }
        if(!flag) cout << "YES\n";
        else cout << "NO\n";
    }
    return 0;
}