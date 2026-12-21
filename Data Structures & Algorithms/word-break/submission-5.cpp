class Solution {
public:
    bool match(string& bigWord, int start, int len, string& smallWord) {
        for (int i=0; i<len; i++) {
            if (bigWord[start+i] != smallWord[i]) return false;
        }
        return true;
    }

    bool dfs(string& s, vector<string>& wordDict, int i, vector<int>& dp) {
        if (dp[i] != -1) return dp[i];

        int currLen = (s.size()-i);

        for (string& word: wordDict) {
            if (word.size() > currLen) continue;
            if (match(s, i, word.size(), word)) {
                if (dfs(s, wordDict, i+word.size(), dp)) {
                    dp[i] = 1;
                    return true;
                }
            }
        }

        dp[i] = 0;
        return false;
    }

    bool wordBreak(string s, vector<string>& wordDict) {
        vector<int> dp(s.size()+1, -1);
        dp[s.size()] = 1;

        return dfs(s, wordDict, 0, dp);
    }
};
