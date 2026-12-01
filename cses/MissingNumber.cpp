#include <stdio.h>

#define ll long long int
int main(){

    ll n;
    scanf("%lld", &n);getchar();
    ll sum = (n * (n+1))/2;
    ll curr = 0;
    for(int i=0;i<n-1;i++){
        ll x;
        scanf("%lld",&x);getchar();
        curr += x;
    }
    printf("%lld\n", sum - curr);
    return 0;
}