#include <iostream>
#include <vector>
using namespace std;


struct Node{
    int arr[16];
};


const int MAKS = 2e5;
Node segtree[4*MAKS];

Node combine(const Node &left, const Node &right){
    Node res;
    for(int i=0;i<16;i++){
        res.arr[i] = right.arr[left.arr[i]];
    }

    return res;
}

Node createNode(char iniType, int iniK){
    Node res;
    if(iniType == '+'){
        for(int i=0;i<16;i++){
            res.arr[i] = (i + iniK) % 16;
        }
    }else{
        for(int i=0;i<16;i++){
            res.arr[i] = (i ^ iniK);
        }
    }
    return res;
}


void buildTree(int idx, int iniLeft, int iniRight, vector<Node> &tree){

    if(iniLeft == iniRight){
        segtree[idx] = tree[iniLeft];
        return;
    }

    int iniMid = iniLeft + (iniRight - iniLeft)/2;
    buildTree(idx * 2, iniLeft, iniMid, tree);
    buildTree(idx * 2 + 1, iniMid+1, iniRight, tree);

    segtree[idx] = combine(segtree[idx*2], segtree[idx*2+1]);
}

void updateTree(int idx, int iniLeft, int iniRight, int position, Node &newValue){
    if(iniLeft == iniRight){
        segtree[idx] = newValue;
        return;
    }

    int iniMid = iniLeft + (iniRight - iniLeft)/2;
    if(position <= iniMid) updateTree(idx*2, iniLeft, iniMid, position, newValue);
    else updateTree(idx*2+1, iniMid+1, iniRight, position, newValue);

    segtree[idx] = combine(segtree[idx*2], segtree[idx*2+1]);    
}

int iniN,iniQ;

signed main(){
    cin >> iniN >> iniQ;

    vector<Node> tree(iniN+1);

    for(int i=1;i<=iniN;i++){
        char iniChar;
        int iniK;
        cin >> iniChar >> iniK;
        tree[i] = createNode(iniChar, iniK);
    }

    buildTree(1,1,iniN, tree);
    while(iniQ--){
        int position;
        char iniChar;
        int iniK;
        cin >> position >> iniChar >> iniK;

        Node updatedNode = createNode(iniChar, iniK);
        updateTree(1,1,iniN, position, updatedNode);
        cout << segtree[1].arr[0] << "\n";
    }
    return 0;
}