#include <iostream>

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);

    int tc;
    std::cin >> tc;
    const int size = 1e4+5;
    int arr[tc+1];
    int listOfOcc[size];
    int indexOfOcc[size];
    for(int i=0;i<tc;i++){
        int x;
        std::cin >> x;
        arr[i] = x;
        listOfOcc[x] = 1;
        indexOfOcc[x] = i+1;
    }
    for(int i=0;i<tc;i++){
        if(listOfOcc[100 - arr[i]] == 1 && 100-arr[i] != 50){
            int fi = indexOfOcc[100-arr[i]];
            int se = i+1;
            if (fi < se) {
                std::cout << fi << "\n" << se << '\n';
                break;
            } else {
                std::cout << se << "\n" << fi << '\n';
                break;
            }
        }
    }
    return 0;
}