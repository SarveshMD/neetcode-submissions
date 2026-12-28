class Solution {
public:
    int total_sum;

    int dfs(vector<int>& nums, int idx, int target, vector<vector<int>>& dp) {
        if (target < -total_sum || target > total_sum) return 0;

        int target_idx;
        if (target < 0) {
            target_idx = total_sum + std::abs(target);
        }
        else {
            target_idx = target;
        }

        if (dp[idx][target_idx] != -1) return dp[idx][target_idx];

        // if (idx == nums.size() && target == 0) return 1;
        // if (idx >= nums.size()) return 0;

        int res = 0;
        res += dfs(nums, idx+1, target - nums[idx], dp);
        res += dfs(nums, idx+1, target + nums[idx], dp);
        
        dp[idx][target_idx] = res;
        return res;
    }

    int findTargetSumWays(vector<int>& nums, int target) {
        total_sum = std::accumulate(nums.begin(), nums.end(), 0);

        vector<vector<int>> dp(nums.size()+1, vector<int>(2*total_sum + 1, -1));
        
        for (int i=0; i<=2*total_sum; i++) {
            dp[nums.size()][i] = 0;
        }
        dp[nums.size()][0] = 1;
        
        return dfs(nums, 0, target, dp);
    }
};
