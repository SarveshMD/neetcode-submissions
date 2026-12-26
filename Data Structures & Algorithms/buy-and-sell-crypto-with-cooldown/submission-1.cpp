class Solution {
public:
    int dfs(vector<int>& prices, int idx,  bool holding, vector<vector<int>>& dp) {
        if (idx >= prices.size()) return 0;

        int dpi = static_cast<int>(holding);
        
        if (dp[dpi][idx] != -1) return dp[dpi][idx];

        if (holding) {
            // can't buy
            // can sell (skip to idx+2)
            int profitIfSold = prices[idx] + dfs(prices, idx+2, false, dp);
            // or skip the day (skip to idx+1)
            int profitIfHeld = dfs(prices, idx+1, true, dp);

            dp[dpi][idx] = max(profitIfSold, profitIfHeld);
        }
        else {
            // can't sell
            // can buy
            int profitIfBought = -prices[idx] + dfs(prices, idx+1, true, dp);
            // can can skip the day
            int profitIfSkipped = dfs(prices, idx+1, false, dp);
            
            dp[dpi][idx] = max(profitIfBought, profitIfSkipped);
        }

        return dp[dpi][idx];
    }

    int maxProfit(vector<int>& prices) {
        vector<vector<int>> dp(2, vector<int>(prices.size(), -1));

        return dfs(prices, 0, false, dp);
    }
};
