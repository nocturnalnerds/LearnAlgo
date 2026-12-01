#include <iostream>
#include <fstream>

std::string arr[140];

bool stillChanged = false;

bool isValid(int i, int j){
    int count = 0;
    int di[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dj[] = {-1, 0, 1, -1, 1, -1, 0, 1};
    
    for(int d = 0; d < 8; d++){
        int ni = i + di[d];
        int nj = j + dj[d];
        if(ni >= 0 && ni < 140 && nj >= 0 && nj < arr[ni].length()){
            if(arr[ni][nj] == '@') count++;
        }
    }
    if(count < 4){
        arr[i][j] = '.';
        stillChanged = true;
    }
    return (count < 4);
}


int main(){
    std::ifstream inputFile("input.txt");

    if (!inputFile.is_open()) {
        std::cerr << "Error opening file filename.txt" << "\n";
        return 1;
    }

    std::string s;
    int k = 0;
    while (std::getline(inputFile, s)) {
        arr[k] = s;
        k++;
    }
    int ans = 0;
    do{
        stillChanged = false;
        for(int i=0;i<140;i++){
            for(int j=0;j<arr[i].length();j++){
                if(arr[i][j] == '@'){
                    if(isValid(i,j)) ans++;
                }
            }
        }
    }while(stillChanged);
    
    std::cout << ans << "\n";
    inputFile.close();
    return 0;
}