class Solution {
public:
    int minCostClimbingStairs(vector<int>& cost) {
        int n = cost.size();
        vector<int> dp(n, 0);

        int c1 = cost[0];
        int c2 = cost[1];
        
        for (int i=2; i<n; i++) {
            int tmp = c2;
            c2 = min(c1, c2) + cost[i];
            c1 = tmp;
        }

        return min(c1, c2);
    }
};
