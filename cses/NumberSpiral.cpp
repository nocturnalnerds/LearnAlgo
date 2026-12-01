#include <stdio.h>
#pragma GCC optimize("O3")
#define ll long long int

int main(){
    ll tc;
    scanf("%lld", &tc);getchar();
    ll x,y;
    while(tc--){
        scanf("%lld %lld", &y, &x);getchar();

        ll res;
        
        if(y >= x){
            ll resY = (y % 2 == 0) ? y*y: ((y-1)*(y-1))+1;
            res = (y % 2 == 0) ? resY - (x - 1) : resY + (x - 1);
        }else{
            ll resX = (x % 2 != 0) ? x*x: ((x-1)*(x-1))+1;
            res = (x % 2 == 0) ? resX + (y - 1) : resX - (y - 1);
        }
        printf("%lld\n", res);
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