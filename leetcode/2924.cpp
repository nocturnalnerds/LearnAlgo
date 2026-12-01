#include <iostream>
#include <vector>
#include <map>


class Solution {
    public:
    struct Node{
        std::vector<int> bef;
        std::vector<int> aft;
    };
    int findChampion(int n, std::vector<std::vector<int>>& edges) {
        if(n == 1) return 0;
        std::map<int, Node> data;
        for(int i=0;i<n;i++){
            data[i] = Node();
        }
        for(auto i : edges){
            data[i[0]].aft.push_back(i[1]);
            data[i[1]].bef.push_back(i[0]);
        }

        int ans = -1;
        for (auto& i : data) {
            if(i.second.aft.empty() && i.second.bef.empty()) return -1;
            if (i.second.bef.empty()) {
                if(ans != -1) return -1;
                ans = i.first;
            }
        }

        return ans;
    }
    Solution(){
        
    }
};




int main(){
    Solution newSolution = Solution();
    std::vector<std::vector<int>> edges = {{0,2},{1,3},{1,2}};
    std::cout << newSolution.findChampion(4, edges);
    return 0;
}