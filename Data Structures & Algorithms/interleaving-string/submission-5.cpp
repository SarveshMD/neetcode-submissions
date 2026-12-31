class Solution {
public:
    // BOTTOM UP
    bool isInterleave(string s1, string s2, string s3) {
        int p = s1.size();
        int q = s2.size();
        int r = s3.size();
        
        if (p + q != r) return false;

        // 2D dp of [i][j]
        vector<vector<int>> prev(p+1, vector<int>(q+1, 0));
        for (int i=0; i<=p; i++) {
            for (int j=0; j<=q; j++) {
                prev[i][j] = 1;
            }
        }

        for (int k=r-1; k>=0; k--) {
            vector<vector<int>> curr(p+1, vector<int>(q+1, 0));
            for (int i=p; i>=0; i--) {
                for (int j=q; j>=0; j--) {
                    bool res = false;
                    if (i < p && s1[i] == s3[k]) res = res || prev[i+1][j];
                    if (j < q && s2[j] == s3[k]) res = res || prev[i][j+1];
                    curr[i][j] = res;
                }
            }
            prev = std::move(curr);
        }

        return prev[0][0];
    }
};
