#include <iostream>
#include <queue>
#include <algorithm>
#define ll long long int

using namespace std;

ll max(ll a, ll b){
    return (a > b) ? a : b;
}

int main(){
    int tc;
    cin >> tc;
    while(tc--){
        ll N;
        cin >> N;
        priority_queue<ll> pq;
        for(int i=0;i<N;i++){
            ll x;
            cin >> x;
            pq.push(x);
        }
        ll maks = LLONG_MIN;
        while (!pq.empty())
        {
            int top = pq.top();
            pq.pop();
            int second = pq.top();
            pq.pop();
            maks = max(maks, top - second);
        }

        cout << maks << endl;
        
    }
    return 0;
}

/*

3 8 9 3 3 2



9,8 = 1

3,3 = 0

3,2 = 1

*/