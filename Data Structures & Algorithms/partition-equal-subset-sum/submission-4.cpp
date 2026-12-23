class Solution {
public:
    bool dfs(vector<int>& nums, int target, int idx, int currSum, vector<vector<int>>& dp) {
        if (idx >= nums.size()) return false;
        if (currSum > target) return false;
        if (currSum == target) {
            return true;
        }
        
        if (dp[idx][currSum] != -1) return dp[idx][currSum];

        bool res = dfs(nums, target, idx+1, currSum + nums[idx], dp) ||
                   dfs(nums, target, idx+1, currSum, dp);
        
        if (res) {
            dp[idx][currSum] = 1;
            return true;
        }

        dp[idx][currSum] = 0;
        return false;
    }

    bool canPartition(vector<int>& nums) {
        int vector_sum = std::accumulate(nums.begin(), nums.end(), 0);
        if (vector_sum % 2 == 1) return false;
        
        int target = vector_sum / 2;
        vector<vector<int>> dp(nums.size(), vector<int>(target, -1));
        
        return dfs(nums, target, 0, 0, dp);
    }
};
