class Solution {
public:
    vector<pair<int,int>> directions = {
        {-1, 0},
        {1 , 0},
        {0, -1},
        {0, 1}
    };

    int longestIncreasingPath(vector<vector<int>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();

        vector<vector<int>> dp(m, vector<int>(n, 0));

        int max_path = 0;

        for (int i=0; i<m; i++) {
            for (int j=0; j<n; j++) {
                if (dp[i][j] != 0) continue;
                // path can start at any point
                stack<tuple<int,int,bool>> stk; // i, j, level
                stk.push({i,j,false});

                while (!stk.empty()) {
                    auto [ci,cj,ready] = stk.top();
                    stk.pop();
                    if (dp[ci][cj] != 0) continue;

                    if (ready) {
                        int best = 1;
                        for (auto [di,dj]: directions) {
                        int ii = ci + di;
                        int jj = cj + dj;
                        if (ii >= 0 && jj >= 0 && ii < m && jj < n && matrix[ii][jj] > matrix[ci][cj]) {
                            best = max(best, dp[ii][jj] + 1);
                        }
                    }
                        dp[ci][cj] = max(best, dp[ci][cj]);
                        continue;
                    }
                    
                    stk.push({ci,cj,true});

                    for (auto [di,dj]: directions) {
                        int ii = ci + di;
                        int jj = cj + dj;
                        if (ii >= 0 && jj >= 0 && ii < m && jj < n && matrix[ii][jj] > matrix[ci][cj] && dp[ii][jj] == 0) {
                            stk.push({ii,jj,false});
                        }
                    }
                }

                max_path = max(max_path, dp[i][j]);
            }
        }

        return max_path;

    }
};
