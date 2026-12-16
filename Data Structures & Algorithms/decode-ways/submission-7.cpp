class Solution {
public:
    vector<int> dp;

    bool valid(string&s, int i, int len) {
        if (i >= s.size()) return false;
        if (s[i] == '0') return false;
        
        if (len == 2) {
            int converted = stoi(s.substr(i, len));
            if (converted >= 1 && converted <= 26) return true;
        }
        else if (len == 1) {
            int converted = s[i] - '0';
            if (converted >= 1 && converted <= 9) return true;
        }
        return false;
    }

    int decode(string& s, int i) {
        if (i > s.size()) return 0;
        if (i == s.size()) return 1;
        if (dp[i] != -1) return dp[i];

        int ways = 0;
        if (valid(s, i, 1)) {
            ways += decode(s, i+1);
        }
        if (valid(s, i, 2)) {
            ways += decode(s, i+2);
        }

        dp[i] = ways;
        return ways;
    }

    int numDecodings(string s) {
        dp = vector<int>(s.size(), -1);
        return decode(s, 0);
    }
};
