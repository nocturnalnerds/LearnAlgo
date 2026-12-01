#pragma GCC optimize ("O3")
#define ll long long int

class Solution {
public:
    int longestSubarray(vector<int>& nums, int k) {
        const int n = nums.size();
        int maks = 0;

        vector<int> pref(n+1, 0);
        for(int i=0;i<n;i++){
            pref[i+1] = ((pref[i] + nums[i]) % k + k) % k;
        }

        vector<int> mem_pref(k, -1);
        mem_pref[0] = 0;
        
        vector<int> latest_pref(k, -1);

        for(int i=0;i<=n;i++){
            latest_pref[pref[i]] = i;
            if (i > 0 && mem_pref[pref[i]] == -1) {
                mem_pref[pref[i]] = i;
            }
        }

        // //j (2 * nums[j]) % k == curr_rem
        // vector<int> double_mod(k,-1);
        
        // vector<int> active_d;
        
        for(int i=0;i<k;i++){
            if(mem_pref[i] != -1 && latest_pref[i] != -1){
                maks = max(maks, latest_pref[i] - mem_pref[i]);
            }
        }
        // ll curr_pref = 0;
        // for(int i=0;i<n;i++){
        //     curr_pref += nums[i];

        //     int curr_mod = ((curr_pref % k) + k) % k;
            
        //     if(mp[curr_mod] != -1){
        //         maks = std::max(maks, (i + 1) - mp[curr_mod]);
        //     }

        //     // for(int j = i; j >= 0; j--){
        //     //     ll target = (curr_pref - 2LL * nums[j]) % k;
        //     //     ll target_rem = ((target % k) + k) % k;

        //     //     if(mp.count(target_rem)){
        //     //         int start_idx = mp[target_rem];
        //     //         if(start_idx <= j){
        //     //             int len = (i + 1) - start_idx;
        //     //             maks = std::max(maks, len);
        //     //         }
        //     //     }
        //     // }

        //     int d_i = ((2LL * nums[i]) % k + k) % k;
        //     if(!double_mod[d_i] != -1){
        //         active_d.push_back(d_i);
        //     }
        //     double_mod[d_i] = i;

        //     for(int d : active_d){
        //         int target_rem = (curr_mod - d + k) % k;

        //         if (mp[target_rem] != -1) {
        //             int start_idx = mp[target_rem];
        //             if ((i + 1) - start_idx > maks) {
        //                 if (start_idx <= double_mod[d]) {
        //                     maks = (i + 1) - start_idx;
        //                 }
        //             }
        //         }
        //     }
            
        //     if(mp[curr_mod] == -1){
        //         mp[curr_mod] = i + 1;
        //     }
        // }

        vector<int> dp_maks(k, -1);
        for(int i=n-1;i>=0;i--){
            dp_maks[pref[i + 1]] = max(dp_maks[pref[i + 1]], i + 1);

            int double_mod = ((2LL * nums[i]) % k + k) % k;
            for (int it = 0; it < k; it++) {
                int start_idx = mem_pref[it];
                if (start_idx != -1 && start_idx <= i) {
                    int r_end = (it + double_mod) % k;
                    int end_idx = dp_maks[r_end];
                    if (end_idx != -1) {
                        maks = max(maks, end_idx - start_idx);
                    }
                }
            }
        }

        return maks;
    }
};

#pragma GCC optimize("O3,unroll-loops")
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums, int k) {
        // Fast I/O
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = nums.size();
        int maks = 0;

        // prefix_mod[idx] = P[idx] % k
        vector<int> pref(n + 1, 0);
        for (int i = 0; i < n; i++) {
            pref[i + 1] = ((pref[i] + nums[i]) % k + k) % k;
        }

        // 1. Earliest index where prefix remainder 'r' appears
        vector<int> earliest_pref(k, -1);
        earliest_pref[0] = 0;

        // 2. Latest index where prefix remainder 'r' appears
        vector<int> latest_pref(k, -1);

        for (int i = 0; i <= n; i++) {
            latest_pref[pref[i]] = i;
            if (i > 0 && earliest_pref[pref[i]] == -1) {
                earliest_pref[pref[i]] = i;
            }
        }

        // Case 1: Subarrays divisible without any negation
        for (int r = 0; r < k; r++) {
            if (earliest_pref[r] != -1 && latest_pref[r] != -1) {
                maks = max(maks, latest_pref[r] - earliest_pref[r]);
            }
        }

        // 3. Rightmost ending index for each remainder AFTER index j
        // dp_maks[r][j] equivalent: we populate from right to left
        vector<int> dp_maks(k, -1);

        for (int j = n - 1; j >= 0; j--) {
            // Include prefix index j + 1 as ending candidate
            dp_maks[pref[j + 1]] = max(dp_maks[pref[j + 1]], j + 1);

            // If we negate nums[j], we need:
            // P[i+1] - P[start_idx] - 2 * nums[j] == 0 (mod k)
            // P[i+1] == P[start_idx] + 2 * nums[j] (mod k)
            int double_mod = ((2LL * nums[j]) % k + k) % k;

            // We want to pair with the earliest start_idx <= j
            // For a candidate start_idx with prefix remainder 'r_start':
            // The required ending remainder is r_end = (r_start + double_mod) % k
            for (int r_start = 0; r_start < k; r_start++) {
                int start_idx = earliest_pref[r_start];
                if (start_idx != -1 && start_idx <= j) {
                    int r_end = (r_start + double_mod) % k;
                    int end_idx = dp_maks[r_end];
                    if (end_idx != -1) {
                        maks = max(maks, end_idx - start_idx);
                    }
                }
            }
        }

        return maks;
    }
};