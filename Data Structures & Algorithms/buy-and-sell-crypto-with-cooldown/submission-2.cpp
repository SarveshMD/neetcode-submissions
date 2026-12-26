class Solution {
public:
    struct StackItem {
        int idx;
        bool holding;
        bool ready;
    };

    int maxProfit(vector<int>& prices) {
        vector<vector<int>> dp(2, vector<int>(prices.size()+2, -1));
        for (int i=0; i<2; i++) {
            for (int j=prices.size(); j<prices.size()+2; j++) {
                dp[i][j] = 0;
            }
        }

        stack<StackItem> stk;
        stk.push({0, false, false}); // { idx, holding, ready }

        while (!stk.empty()) {
            auto [idx, holding, ready] = stk.top();
            stk.pop();

            if (idx >= prices.size()) continue;

            int dpi = static_cast<int>(holding);

            if (dp[dpi][idx] != -1) continue;

            if (holding) {
                // can't buy
                // can sell (skip to idx+2)
                // or skip the day (skip to idx+1)
                if (!ready) {
                    stk.push({idx, holding, true});
                    stk.push({idx+2, false, false});
                    stk.push({idx+1, true, false});
                }
                else {
                    int profitIfSold = prices[idx] + dp[0][idx+2]; //dfs(prices, idx+2, false, dp);
                    int profitIfHeld = dp[1][idx+1]; //dfs(prices, idx+1, true, dp);
                    dp[dpi][idx] = max(profitIfSold, profitIfHeld);
                }
            }
            else {
                // can't sell
                // can buy
                // can can skip the day
                if (!ready) {
                    stk.push({idx, holding, true});
                    stk.push({idx+1, true, false});
                    stk.push({idx+1, false, false});
                }
                else {
                    int profitIfBought = -prices[idx] + dp[1][idx+1]; // dfs(prices, idx+1, true, dp);
                    int profitIfSkipped = dp[0][idx+1]; // dfs(prices, idx+1, false, dp);
                    dp[dpi][idx] = max(profitIfBought, profitIfSkipped);
                }
            }
        }

        return dp[0][0];
    }
};
