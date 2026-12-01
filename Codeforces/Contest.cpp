#include <iostream>
#include <map>
#include <algorithm>
#include <vector>
#include <stack>
#include <set>
#include <unordered_set>
#include <utility>
#include <numeric>
#include <sstream>
#include <ranges>
#include <math.h>
#include <util.h>
#include <semaphore.h>
#include <tuple>
#include <queue>

using namespace std;

#define ll long long

const int MAXN = 3e5 + 5;
vector<ll> spf(MAXN, 0);

void sieve(){
    for(int i = 2; i <= MAXN; i++){
        if(spf[i] == 0){
            for(int j = i; j < MAXN; j += i){
                if(spf[j] == 0) spf[j] = i;
            }
        }
    }
}

ll gcd(ll a, ll b){
    if(b == 0) return a;
    else return gcd(b, a % b);
}

void binser(vector<int>& arr, int left, int right, int k){
    while(left < right){
        int mid = left + (right - left) / 2;
        int pivot = arr[mid];

        int i = left, j = right;
        while(i <= j){
            while(arr[i] < pivot) i++;
            while(arr[j] > pivot) j--;
            if(i <= j){
                swap(arr[i], arr[j]);
                i++;
                j--;
            }
        }

        if(k <= j) right = j;
        else if(k >= i) left = i;
        else break;
    }
}


int main() {
    // i hope this compensate the inefficieny of my algo
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve();
    int tc;
    cin >> tc;
    while (tc--) {
        int n,q;
        cin >> n >> q;
        vector<int> arr(n);
        for(int i=0;i<n;i++){
            cin >> arr[i];
        }
        
        sort(arr.begin(), arr.end());

        vector<ll> diff;

        vector<int> xorsBuf;

        for(int i = 0; i <= 70; i++){
            ll curr_diff = static_cast<ll>(arr.back() - arr.front());
            diff.push_back(curr_diff);
            if(curr_diff == 0 || i == 70) break;

            xorsBuf.clear();

            for(int it = 0; it < n; it++){
                int ai = arr[it];
                for(int k = it + 1; k < n; k++){
                    xorsBuf.push_back(ai ^ arr[k]);
                }
            }
            nth_element(xorsBuf.begin(), xorsBuf.begin() + (n - 1), xorsBuf.end());
            sort(xorsBuf.begin(), xorsBuf.begin() + n);
            arr.assign(xorsBuf.begin(), xorsBuf.begin() + n);
        }

        int lastIdx = static_cast<int>(diff.size() - 1);
        ll tailValue = diff.back();

        while(q--){
            int x;
            cin >> x;
            if(x <= lastIdx){
                cout << diff[x] << "\n";
            } else {
                cout << tailValue << "\n";
            }
        }
    }

    return 0;
}