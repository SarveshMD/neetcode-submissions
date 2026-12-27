class Solution {
public:
    int dfs(vector<int>& coins, int idx, int target, vector<vector<int>>& dp) {
        if (idx >= coins.size() || dp[idx][target] != -1) return dp[idx][target];

        int combinations = 0;

        if (coins[idx] <= target)
            combinations += dfs(coins, idx, target - coins[idx], dp);
        combinations += dfs(coins, idx+1, target, dp);

        dp[idx][target] = combinations;
        return dp[idx][target];
    }

    int change(int amount, vector<int>& coins) {
        vector<vector<int>> dp(coins.size()+1, vector<int>(amount + 1, -1));
        for (int i=0; i<=amount; i++) {
            dp[coins.size()][i] = 0;
        }
        for (int i=0; i<coins.size(); i++) {
            dp[i][0] = 1;
        }

        return dfs(coins, 0, amount, dp);
    }
};
