class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int total_sum = std::accumulate(nums.begin(), nums.end(), 0);
        if (total_sum < std::abs(target)) return 0;

        vector<vector<int>> dp(nums.size()+1, vector<int>(2*total_sum + 1, 0));
        
        for (int i=0; i<=2*total_sum; i++) {
            dp[nums.size()][i] = 0;
        }
        dp[nums.size()][total_sum] = 1;
        
        for (int idx=nums.size()-1; idx>=0; idx--) {
            for (int j=-total_sum; j<=total_sum; j++) {
                int left_bound = j - nums[idx];
                int right_bound = j + nums[idx];
                if (left_bound >= -total_sum) {
                    dp[idx][j+total_sum] += dp[idx+1][left_bound + total_sum];
                }
                if (right_bound <= total_sum) {
                    dp[idx][j+total_sum] += dp[idx+1][right_bound + total_sum];
                }
            }
        }

        return dp[0][target+total_sum];
    }
};
