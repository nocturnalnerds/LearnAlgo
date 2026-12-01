#include <iostream>
#include <queue>
#include <utility>
#include <stack>
#include <vector>
#include <string.h>
#include <cstring>
#include <cmath>
using namespace std;
#define ll long long int
#define pb push_back
#define mp make_pair
#define ld long double

ll gcd(ll a, ll b)
{
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

ll min(ll a, ll b){
    return (a < b) ? a : b;
}

pair<ll,ll> toFrac(string X){
    ll pred = 0, pem = 1;
    
    bool flag = 0;
    int count = 0;

    for(auto c : X){
        if(c == '.'){
            flag = true;
            continue;
        }
        pred = pred * 10 + (c - '0');
        if(flag) count++;
    }

    while(count--) pem *= 10;

    ll gecede = gcd(pred,pem);
    return {pred/gecede, pem/gecede};
}

int main(){
    string iniUntukX;
    cin >> iniUntukX;
    ll iniL,iniR;
    cin >> iniL >> iniR;

    auto [p,q] = toFrac(iniUntukX);

    ll multiK = q;
    ll multiS = p;

    if(multiS < multiK * iniL || multiS > multiK * iniR){
        cout << "-1\n"; return 0;
    }


    vector<ll> ans(multiK, iniL);

    ll diff = multiS - multiK * iniL;
    ll addition = iniR - iniL;

    for(int i=0;i<multiK && diff > 0;i++){
        ll inc = min(addition, diff);
        ans[i] += inc;
        diff -= inc;
    }

    if(diff != 0){
        cout << "-1\n"; return 0;
    }

    cout << multiK << "\n";
    for(auto i : ans) cout << i << " ";
    cout << "\n";

    return 0;
}