#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T; 
    if (!(cin >> T)) return 0;
    while (T--) {
        int N; ll P1, P2;
        cin >> N >> P1 >> P2;
        vector<ll> A(N);
        for (auto &x : A) cin >> x;

        // 1) Build sorted list S = A + P1 + P2
        vector<ll> S = A;
        S.push_back(P1);
        S.push_back(P2);
        sort(S.begin(), S.end());
        int n = (int)S.size();

        // 2) Gaps between neighbors
        vector<ll> G(max(0, n-1), 0);
        for (int i = 0; i+1 < n; ++i) G[i] = S[i+1] - S[i];

        // 3) Find one index for P1 and P2 (any occurrence in an equal block is OK)
        int idx1 = -1, idx2 = -1;
        for (int i = 0; i < n; ++i) {
            if (idx1 == -1 && S[i] == P1) idx1 = i;
            if (idx2 == -1 && S[i] == P2) idx2 = i;
        }

        // 4) Propagate from P1 and P2
        const ll INF = 0; // we’ll fill both sides; 0 at the start
        vector<ll> F1(n, 0), B1(n, 0), F2(n, 0), B2(n, 0);

        // From P1
        for (int i = idx1; i+1 < n; ++i) F1[i+1] = max(F1[i], G[i]);      // right
        for (int i = idx1; i-1 >= 0; --i) B1[i-1] = max(B1[i], G[i-1]);   // left

        // From P2
        for (int i = idx2; i+1 < n; ++i) F2[i+1] = max(F2[i], G[i]);      // right
        for (int i = idx2; i-1 >= 0; --i) B2[i-1] = max(B2[i], G[i-1]);   // left

        // 5) Map each A[i] to its index in S without lower_bound
        unordered_map<ll, vector<int>> pos;
        pos.reserve(n * 2);
        for (int i = 0; i < n; ++i) pos[S[i]].push_back(i);

        // For stable pop from the back, reverse the vectors (optional)
        for (auto &kv : pos) reverse(kv.second.begin(), kv.second.end());

        // 6) Output in original order
        for (int i = 0; i < N; ++i) {
            int k = pos[A[i]].back(); pos[A[i]].pop_back();
            ll d1 = (k >= idx1) ? F1[k] : B1[k];
            ll d2 = (k >= idx2) ? F2[k] : B2[k];
            cout << min(d1, d2) << (i+1==N?'\n':' ');
        }
    }
    return 0;
}
