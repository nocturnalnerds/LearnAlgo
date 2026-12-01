#include <iostream>
#include <vector>

using namespace std;

int main(int argc, char **argv){
    long long int N;
    cin >> N;
    if(N == 1){
        cout << 1 << '\n';
        return 0;
    }
    if(N <= 3){
        cout << "NO SOLUTION\n";
        return 0;
    }
    long long int start = (N % 2 == 0) ? N : N - 1;
    long long int start2 = (N % 2 != 0) ? N : N - 1;
    int i = 2;
    while(i <= start) {
        cout << i << " ";
        i += 2;
    }

    i = 1;
    while(i <= start2){
        cout << i << " ";
        i += 2;
    }
    return 0;
}