#include <iostream>
using namespace std;

#define ll long long

const int SZ = 1000 + 5;
char G[SZ][SZ];

inline int isBad2x2(int x, int y){
    bool a = (G[x][y] == '.');
    bool b = (G[x][y+1] == '.');
    bool c = (G[x+1][y] == '.');
    bool d = (G[x+1][y+1] == '.');

    int dot = a + b + c + d;

    // odd number of dots: 1 or 3 -> bad
    if (dot & 1) return 1;  

    // exactly two dots: bad only if diagonal
    if (dot == 2 && ((a && d) || (b && c))) return 1;

    return 0; // otherwise good
}

void revalidate(int x, int y, bool add, ll &bad, int n, int m){
    for(int dx = -1; dx <= 0; ++dx){
        for(int dy = -1; dy <= 0; ++dy){
            int xx = x + dx, yy = y + dy;
            if (xx >= 0 && xx + 1 < n && yy >= 0 && yy + 1 < m){
                bad += add ? isBad2x2(xx, yy) : -isBad2x2(xx, yy);
            }
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; 
    cin >> n >> m;

    for(int i = 0; i < n; ++i)
        for(int j = 0; j < m; ++j)
            cin >> G[i][j];

    ll bad = 0;
    if (n >= 2 && m >= 2){
        for(int i = 0; i + 1 < n; ++i)
            for(int j = 0; j + 1 < m; ++j)
                bad += isBad2x2(i, j);
    }

    int q; 
    cin >> q;
    while(q--){
        int x, y; 
        cin >> x >> y;
        --x; --y;

        revalidate(x, y, /*add=*/false, bad, n, m);

        G[x][y] = (G[x][y] == '.') ? '#' : '.';

        revalidate(x, y, /*add=*/true, bad, n, m);

        cout << (bad == 0 ? "YES" : "NO") << '\n';
    }
    return 0;
}
