#include <stdio.h>
#pragma GCC optimize("O3")
#define ll long long int

int main(){
    ll N;
    scanf("%lld", &N);
    ll sum = (N * (N + 1))/2;
    if(sum % 2 != 0) printf("NO\n");
    else{
    }
    
    
    return 0;
    
}

/*
2 3 4 5
7 1 2 4 
6 5 3

2 3 4 5 6
8 1 2 3 4
7 6 5 

9
1 2 3 4 5 6 7 8 9
9 1 2 3 5
8 7 6 4
*/