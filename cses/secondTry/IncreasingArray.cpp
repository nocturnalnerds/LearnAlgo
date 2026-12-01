#include <iostream>
#include <vector>

using namespace std;

int main(int argc, char **argv){
    long long int N;
    cin >> N;
    long long int prev = -1;
    long long int x;
    long long int sum = 0;
    for(size_t i = {0uz};i<N;i++){
        cin >> x;
        if(prev > x){
            sum += (prev - x);
            x = prev;
        }else{
            prev = x;
        }
    }
    cout << sum << '\n';
}