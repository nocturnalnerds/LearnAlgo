#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include <numeric>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C; 
    if (!(cin >> R >> C)) return 0;
    int N; cin >> N;

    vector<string> names(N);
    vector<int> isDisruptive(N, 0);
    unordered_map<string,int> id;

    for (int i = 0; i < N; ++i) {
        string nm, status;
        cin >> nm >> status;
        names[i] = nm;
        id[nm] = i;
        isDisruptive[i] = (status == "DISRUPTIVE");
    }

    auto within = [&](int r, int c){ return r>=0 && r<R && c>=0 && c<C; };

    int P = R*C;
    vector<vector<int>> adj(P);
    for (int r=0; r<R; ++r) {
        for (int c=0; c<C; ++c) {
            int u = r*C + c;
            const int dr[4] = {-1,1,0,0};
            const int dc[4] = {0,0,-1,1};
            for (int k=0; k<4; ++k) {
                int nr=r+dr[k], nc=c+dc[k];
                if (within(nr,nc)) adj[u].push_back(nr*C+nc);
            }
        }
    }

    int F; cin >> F;
    vector<vector<char>> friendM(N, vector<char>(N, 0));
    for (int i=0; i<F; ++i) {
        string a,b; cin >> a >> b;
        int u=id[a], v=id[b];
        friendM[u][v] = friendM[v][u] = 1;
    }

    int V; cin >> V;
    vector<vector<char>> rivalM(N, vector<char>(N, 0));
    for (int i=0; i<V; ++i) {
        string a,b; cin >> a >> b;
        int u=id[a], v=id[b];
        rivalM[u][v] = rivalM[v][u] = 1;
    }

    vector<int> order(N);
    iota(order.begin(), order.end(), 0);
    auto degreeScore = [&](int s)->int{
        int deg = 0;
        for (int t=0; t<N; ++t) {
            deg += rivalM[s][t];
        }
        if (isDisruptive[s]) {
            for (int t=0; t<N; ++t) if (isDisruptive[t] && t!=s) ++deg;
        }
        for (int t=0; t<N; ++t) deg += friendM[s][t]>0;
        return deg;
    };
    sort(order.begin(), order.end(), [&](int a, int b){
        int da = degreeScore(a), db = degreeScore(b);
        if (da != db) return da > db;
        return a < b;
    });

    vector<int> posOfStudent(N, -1);
    vector<int> occupant(P, -1);

    // Start best at 0 — per your request, print 0 if no valid arrangement exists.
    int best = 0;

    int totalFriendPairs = 0;
    for (int i=0;i<N;++i) for (int j=i+1;j<N;++j) if (friendM[i][j]) ++totalFriendPairs;

    function<void(int,int,int)> dfs = [&](int idx, int placedCount, int currentScore){
        if (idx == N) {
            best = max(best, currentScore);
            return;
        }

        // *** PRUNING REMOVED (it could incorrectly prune valid branches) ***
        // if (currentScore + totalFriendPairs < best) return;

        int s = order[idx];

        for (int cell=0; cell<P; ++cell) if (occupant[cell] == -1) {
            int add = 0;
            bool ok = true;
            for (int nb : adj[cell]) {
                int t = occupant[nb];
                if (t == -1) continue;
                if (rivalM[s][t]) { ok = false; break; }
                if (isDisruptive[s] && isDisruptive[t]) { ok = false; break; }
                if (friendM[s][t]) ++add;
            }
            if (!ok) continue;

            occupant[cell] = s;
            posOfStudent[s] = cell;

            dfs(idx+1, placedCount+1, currentScore + add);

            posOfStudent[s] = -1;
            occupant[cell] = -1;
        }
    };

    dfs(0, 0, 0);

    cout << best << "\n";
    return 0;
}
