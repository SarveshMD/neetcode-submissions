class Solution {
public:
    // BOTTOM UP
    bool isInterleave(string s1, string s2, string s3) {
        int p = s1.size();
        int q = s2.size();
        int r = s3.size();
        
        if (p + q != r) return false;

        // 2D dp of [i][j]
        vector<vector<int>> dp(p+1, vector<int>(q+1, 0));
        dp[p][q] = 1;

        for (int i=p; i>=0; i--) {
            for (int j=q; j>=0; j--) {
                bool res = dp[i][j];
                if (i < p && s1[i] == s3[i+j]) res = res || dp[i+1][j];
                if (j < q && s2[j] == s3[i+j]) res = res || dp[i][j+1];
                dp[i][j] = res;
            }
        }

        return dp[0][0];
    }
};
