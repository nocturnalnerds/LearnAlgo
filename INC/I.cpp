#include <iostream>
#include <vector>
#include <queue>
#include <cstring>
using namespace std;

#define ll long long int

const int sz = 1e3 + 5;
char map[sz][sz];
char vis[sz][sz];

int iniN, iniM;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

bool isInMap(int x, int y){
    return x >= 0 && y >= 0 && x < iniN && y < iniM;
}

bool cekKotak(int xx, int yy) {
    queue<pair<int, int>> q;
    q.push({xx, yy});
    vis[xx][yy] = true;

    int xxmin = xx, xxmax = xx;
    int yymin = yy, yymax = yy;
    int count = 1;

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        for (int d = 0; d < 4; ++d) {
            int nx = x + dx[d];
            int ny = y + dy[d];

            if (isInMap(nx, ny) && !vis[nx][ny] && map[nx][ny] == '.') {
                vis[nx][ny] = true;
                q.push({nx, ny});
                count++;
                xxmin = min(xxmin, nx);
                xxmax = max(xxmax, nx);
                yymin = min(yymin, ny);
                yymax = max(yymax, ny);
            }
        }
    }

    int area = (xxmax - xxmin + 1) * (yymax - yymin + 1);
    return area == count;
}

bool cekSemuaKotak() {
    memset(vis, 0, sizeof(vis));

    for (int i = 0; i < iniN; i++) {
        for (int j = 0; j < iniM; j++) {
            if (!vis[i][j] && map[i][j] == '.') {
                if (!cekKotak(i, j))
                    return false;
            }
        }
    }

    return true;
}


int main() {
    cin >> iniN >> iniM;
    
    for(int i=0;i<iniN;i++){
        cin >> map[i];
    }

    int Q;
    cin >> Q;
    while(Q--){
        int x, y;
        cin >> x >> y;
        --x; --y;

        if(map[x][y] == '.') map[x][y] = '#';
        else map[x][y] = '.';

        if(cekSemuaKotak()) cout << "RECTANGLES\n";
        else cout << "NO\n";
    }

    return 0;
}
