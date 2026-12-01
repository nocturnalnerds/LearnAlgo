#include <iostream>
#include <vector>

using namespace std;

int main(int argc, char **argv){
    long long int n,res;
    cin >> n;
    res = n*(n+1)/2;
    n -= 1;
    vector<long long int> arr(n);
    for(size_t i={0uz}; i<n;i++){
        cin >> arr[i];
    }

    for(size_t i={0uz};i<n;i++){
        res -= arr[i];
    }
    cout << res << '\n';
}