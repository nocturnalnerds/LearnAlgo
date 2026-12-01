#include <stdio.h>
#include <iostream>

#define ll long long int
int main(){

    ll n;
    scanf("%lld", &n);getchar();
    if(n == 1){
        std::cout << 1 << "\n";
        return 0;
    }
    if(n <= 3){
        std::cout << "NO SOLUTION\n";
        return 0;
    }
    ll large_even = (n % 2 == 0) ? n : n-1;
    ll large_odd = (n % 2 != 0) ? n : n-1;
    if(n % 2 == 0){
        for(int i=2; i <= large_even; i+=2){
        std::cout << i << " ";
        }

        for(int i=1; i <= large_odd; i+=2){
            std::cout << i << " ";
        }
    }else{
        for(int i=large_even; i > 0; i-=2){
            std::cout << i << " ";
        }
        
        for(int i=large_odd; i >= 1; i-=2){
            std::cout << i << " ";
        }    
    }
    
    std::cout << "\n";
    return 0;
}