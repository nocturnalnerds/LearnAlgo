#include <iostream>
#include <queue>
#include <utility>
#include <stack>
#include <vector>
#include <string.h>
#include <cstring>
#include <map>
#include <algorithm>
using namespace std;
#define pb push_back
#define ld long double
#define ll long long int

ll max(ll a, ll b){
    return (a > b) ? a : b;
}

int main(){
    ll iniN;
    cin >> iniN;

    vector<ll> arr(iniN+1);
    for(ll i=0;i<iniN;i++){
        cin >> arr[i];
    }

    bool flag = 1;
    for(ll i=0;i<iniN-1;i++){
        if(arr[i] != arr[i+1]){
            flag = 0;
            break;
        }
    }

    if(flag){
        cout << "0\n";
        return 0;
    }

    ll prevDir = 0;
    ll changes = 0;

    for(ll i=0;i<iniN-1;i++){
        ll diff = arr[i+1] - arr[i];
        if(diff == 0) continue; // kalau grafiknya flat, gak usah di ganti
        ll currDir = (diff > 0 ? 1 : -1);
        // kalau ada berubah, cek asal gak dari flat
        if(prevDir != 0 && currDir != prevDir){
            changes++;
        }
        prevDir = currDir;
    }

    ll countSeharusnya = changes+1;

    vector<ll> arrb(arr.begin(), arr.begin() + iniN);
    sort(arrb.begin(), arrb.end());
    
    // langsung ajalah 
    ll makss = 0;
    ll it = 0;
    while(it < iniN){
        ll k = it + 1;
        while(k < iniN && arrb[k] == arrb[it]){
            k++;
        }

        ll span = k - it;
        ll yVal = arrb[it];

        ll spanStart = arr[0] - yVal;
        ll spanEnd = arr[iniN-1] - yVal;

        bool sameSide = (spanStart!= 0 && spanEnd != 0 && ((spanStart > 0) == (spanEnd > 0)));
        
        ll adaBump = span;
        if(sameSide && (span % 2 == 1)) adaBump = span+1;

        if (adaBump > makss) makss = adaBump;
        it = k;
    }

    cout << max(countSeharusnya, makss) << "\n";
    return 0;
}