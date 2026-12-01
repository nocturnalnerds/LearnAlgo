#include <iostream>
#include <vector>

class Solution {
public:
    int numberOfPairs(std::vector<int>& nums1, std::vector<int>& nums2, int k) {
        int count = 0;
        for(int i=0;i<nums1.size();i++){
            for(int j=0;j<nums2.size();j++){
                if(!(nums1[i] % (nums2[j] * k))) ++ count;
            }
        }
        return count;
    }
};

int main(){
    std::vector<int> nums1 = {1, 3, 4};
    std::vector<int> nums2 = {1, 3, 4};
    int k = 1;
    Solution sol;
    std::cout << sol.numberOfPairs(nums1, nums2, k) << std::endl;
    return 0;
}