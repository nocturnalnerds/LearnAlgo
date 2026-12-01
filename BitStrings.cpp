#include <iostream>

#define ll long long int

const ll MOD = 1e9 + 7;

ll powMod(ll a, ll b) {
    if (b == 0) return 1;

    ll half = powMod(a, b >> 1);
    ll res = (half * half) % MOD;

    if (b & 1)
        res = (res * a) % MOD;

    return res;
}

int main(){
    ll n;
    scanf("%lld",&n);getchar();
    printf("%lld\n", powMod(2,n));
    return 0;
}