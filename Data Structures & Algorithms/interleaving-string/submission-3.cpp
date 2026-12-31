class Solution {
public:
    bool dfs(string& s1, string& s2, string& s3, int i, int j, int k, vector<vector<vector<int>>>& dp) {
        if (k >= s3.size()) return true;
        if (i < s1.size() && j < s2.size() && dp[i][j][k] != -1) return dp[i][j][k];

        if (i < s1.size()) {
            if (s1[i] == s3[k]) {
                dp[i][j][k] = dfs(s1, s2, s3, i+1, j, k+1, dp);
            }
        }
        if (j < s2.size()) {
            if (s2[j] == s3[k]) {
                if (dp[i][j][k] == -1 || dp[i][j][k] == 0) {
                    dp[i][j][k] = dfs(s1, s2, s3, i, j+1, k+1, dp);
                }
            }
        }

        if (dp[i][j][k] == -1) {
            dp[i][j][k] = 0;
        }

        return dp[i][j][k];
    }

    bool isInterleave(string s1, string s2, string s3) {
        int p = s1.size();
        int q = s2.size();
        int r = s3.size();
        
        if (p + q != r) return false;

        // 3D dp of [i][j][k]
        vector<vector<vector<int>>> dp(p+1, vector<vector<int>>(q+1, vector<int>(r+1, 0)));
        for (int i=0; i<=p; i++) {
            for (int j=0; j<=q; j++) {
                dp[i][j][r] = 1;
            }
        }
        
        // return dfs(s1, s2, s3, 0, 0, 0, dp);

        for (int i=p; i>=0; i--) {
            for (int j=q; j>=0; j--) {
                for (int k=r-1; k>=0; k--) {
                    // bool res = false;
                    // if (s1[i] == s3[k]) {
                    //     res = res || dp[i+1][j][k+1];
                    // }
                    // if (!res && s2[j] == s3[k]) {
                    //     res = res || dp[i][j+1][k+1];
                    // }
                    bool res = false;
                    if (i < p && s1[i] == s3[k]) res = res || dp[i+1][j][k+1];
                    if (j < q && s2[j] == s3[k]) res = res || dp[i][j+1][k+1];
                    dp[i][j][k] = res;
                    // dp[i][j][k] = dp[i+1][j][k+1] || dp[i][j+1][k+1];
                }
            }
        }

        return dp[0][0][0];



    }
};
