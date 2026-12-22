class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n, 1);

        for (int i=0; i<n; i++) {
            int max_lis = INT_MIN;
            for (int j=0; j<i; j++) {
                if (nums[i] > nums[j]) {
                    max_lis = max(max_lis, dp[j]);
                }
            }
            if (max_lis != INT_MIN) dp[i] = max_lis + 1;
        }

        return *max_element(dp.begin(), dp.end());
    }
};
