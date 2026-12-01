#include <stdio.h>
#pragma GCC optimize("O3")
#define ll long long int

int main(){
    ll tc;
    scanf("%lld", &tc);getchar();
    for(ll i=1;i<=tc;i++){
        if(i == 1) printf("%d\n", 0);
        else{
            printf("%lld\n", (ll)(((i*i) * (i*i - 1))/2) - 4*(i-1)*(i-2));
        }
    }
    
    return 0;
    
}

/*

[][][]
[][][]
[][][]

(3 * 3) * (3-1)^2

9 * 4 = 36 

*/