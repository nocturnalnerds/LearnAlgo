µ#include <stdio.h>
#include <iostream>
#define ll long long int
int main(){

    ll n;
    scanf("%lld", &n);getchar();
    ll arr[n+1];
    for(ll i=0;i<n;i++){
        std::cin >> arr[i];
    }
    ll prev = arr[0];
    ll count = 0;
    for(ll i=1;i<n;i++){
        // std::cout << arr[i] << " " << prev << "\n";
        if(arr[i] < prev){
            count += (prev - arr[i]);
            arr[i] = prev;
        }
        prev = arr[i];
    }
    std::cout << count << std::endl;
    return 0;
}


/*
6 10 4 10 2 8 9 2 7 7
6 10 10 10 10 10 10 10 10 10
0 0 6 0 8 2 1 8 3 3

6 + 8 + 2 + 1 + 8 + 3 + 3
*/