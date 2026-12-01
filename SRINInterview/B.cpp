#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

#define ll long long
#define pb push_back

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tc;
    cin >> tc;
    while(tc--){
        ll N, P1, P2;
        cin >> N >> P1 >> P2;

        vector<ll> arr(N);
        for(int i = 0; i < N; i++) cin >> arr[i];

        vector<ll> copyA = arr;
        copyA.pb(P1);
        copyA.pb(P2);
        sort(copyA.begin(), copyA.end());

        int n = copyA.size();
        vector<ll> gap(n - 1);
        for(int i = 0; i + 1 < n; i++)
            gap[i] = copyA[i + 1] - copyA[i];

        int idx1 = -1, idx2 = -1;
        for(int i = 0; i < n; i++) {
            if(idx1 == -1 && copyA[i] == P1) idx1 = i;
            if(idx2 == -1 && copyA[i] == P2) idx2 = i;
        }

        vector<ll> F1(n, 0), B1(n, 0), F2(n, 0), B2(n, 0);

        for(int i = idx1; i + 1 < n; i++) F1[i + 1] = max(F1[i], gap[i]);
        for(int i = idx1; i - 1 >= 0; i--) B1[i - 1] = max(B1[i], gap[i - 1]);

        // from P2
        for(int i = idx2; i + 1 < n; i++) F2[i + 1] = max(F2[i], gap[i]);
        for(int i = idx2; i - 1 >= 0; i--) B2[i - 1] = max(B2[i], gap[i - 1]);

        unordered_map<ll, vector<ll>> pos;
        pos.reserve(n * 2);
        for(int i = 0; i < n; i++) pos[copyA[i]].pb(i);
        for(auto &p : pos) reverse(p.second.begin(), p.second.end());

        for(int i = 0; i < N; i++){
            int k = pos[arr[i]].back(); pos[arr[i]].pop_back();
            ll dist1 = (k >= idx1) ? F1[k] : B1[k];
            ll dist2 = (k >= idx2) ? F2[k] : B2[k];
            cout << min(dist1, dist2) << " ";
        }
        cout << "\n";
    }
    return 0;
}
