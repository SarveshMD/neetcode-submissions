class Solution {
public:
    void dfs(vector<int>& coins, vector<int>& dp, int target) {
        if (dp[target] != INT_MAX) return;

        int min_coins = INT_MAX;

        for (int coin: coins) {
            if (coin <= target) {
                if (dp[target-coin] == INT_MAX) {
                    dfs(coins, dp, target-coin);
                }
                if (dp[target-coin] == INT_MAX || dp[target-coin] == -1) {
                    dp[target-coin] = -1;
                }
                else {
                    min_coins = min(min_coins, 1 + dp[target-coin]);
                }
            }
        }

        dp[target] = min_coins != INT_MAX
            ? min_coins
            : -1;
    }


    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount+1, INT_MAX);
        dp[0] = 0;

        dfs(coins, dp, amount);

        if (dp[amount] == INT_MAX) return -1;
        return dp[amount];
    }
};
