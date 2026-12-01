#include <iostream>
#include <vector>
#include <cstring>
#include <map>

using namespace std;

int main(){
    int tc;
    cin >> tc;
    while(tc--){
        int n;
        cin >> n;
        int diffPlaces = 0;
        map<int,int> places;
        vector<int> arr(n+1);
        for(int i=1;i<=n;i++){
            cin >> arr[i];
            places[arr[i]] = i;
        }
        bool flag = false;
        for(int i=1;i<=n;i++){
            if(places[arr[i]] == i) continue;
            else{
                if(places[arr[i]] != places[i]){
                    flag = true;
                    break;
                }
            }
        }
        
        if(flag) printf("NO\n");
        else printf("YES\n");
    }
    return 0;
}

/*
6
1 6 3 4 5 2

1 -> 1
6 -> 2
3 -> 3
4 -> 4
5 -> 5
2 -> 6

*/