#include <iostream>

int main(){
    FILE *f = fopen("input.txt", "r");
    char turn;
    int range;
    int curr = 50;
    long count = 0;
    while(fscanf(f, "%c%d\n", &turn, &range) != EOF){
        // std::cout << turn << " " << range << std::endl;
        if(turn == 'L'){
            while(range > 0){
                curr--;
                if(curr == 0) count++;
                if(curr < 0){
                    curr = (curr + 100);
                }
                range--;
            }
            std::cout << curr << std::endl;
        }else{
            while(range > 0){
                curr++;
                if(curr > 99){
                    curr %= 100;
                    count++;
                }
                range--;
            }
            std::cout << curr << std::endl;
        }
    }

    std::cout << count << std::endl;

    return 0;
}