#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include <algorithm>


using namespace std;

int main(int argc, char **argv){
    ifstream file("input.txt");

    if (!file.is_open()) {
        cerr << "Failed to open file: input.txt" << endl;
        return 1;
    }

    

    return 0;
}