class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount+1, INT_MAX);
        dp[0] = 0;

        for (int i=1; i<=amount; i++) {
            int min_coins = INT_MAX;
            for (int coin: coins) {
                if (coin <= i && dp[i-coin] != INT_MAX) {
                    min_coins = min(min_coins, 1 + dp[i-coin]);
                }
            }
            dp[i] = min_coins;
        }

        return dp[amount] != INT_MAX
            ? dp[amount]
            : -1;

    }
};
