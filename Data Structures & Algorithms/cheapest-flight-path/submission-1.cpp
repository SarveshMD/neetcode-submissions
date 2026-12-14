class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<int> cost(n, INT_MAX);
        cost[src] = 0;

        for (int i=0; i<k+1; i++) {
            vector<int> level_cost(cost.begin(), cost.end());
            for (auto& flight: flights) {
                if (cost[flight[0]] != INT_MAX) {
                    level_cost[flight[1]] = min(level_cost[flight[1]], cost[flight[0]] + flight[2]);
                }
            }
            cost = vector<int>(level_cost.begin(), level_cost.end());
        }

        return cost[dst] == INT_MAX
            ? -1
            : cost[dst];
    }
};
