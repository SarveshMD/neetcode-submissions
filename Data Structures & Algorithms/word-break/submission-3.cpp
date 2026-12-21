class Solution {
public:
    bool match(string& bigWord, int start, int len, string& smallWord) {
        for (int i=0; i<len; i++) {
            if (bigWord[start+i] != smallWord[i]) return false;
        }
        return true;
    }

    void dfs(string& s, vector<string>& wordDict, int i, bool& res, vector<bool>& visited) {
        if (res || visited[i]) return;
        if (i == s.size()) {
            res = true;
            return;
        }

        visited[i] = true;

        int currLen = (s.size()-i);

        for (string& word: wordDict) {
            if (word.size() > currLen) continue;
            if (match(s, i, word.size(), word)) {
                dfs(s, wordDict, i+word.size(), res, visited);
            }
        }
    }

    bool wordBreak(string s, vector<string>& wordDict) {
        bool res = false;
        vector<bool> visited(s.size()+1, false);

        dfs(s, wordDict, 0, res, visited);

        return res;
    }
};
