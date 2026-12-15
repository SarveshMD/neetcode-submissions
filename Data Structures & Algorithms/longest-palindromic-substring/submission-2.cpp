class Solution {
public:
    pair<int,int> expandAround(string& s, int i, int j, int n) {
        int center = i;
        while (i >= 0 && j < n && s[i] == s[j]) {
            i--;
            j++;
        }
        i++;
        j--;
        return {center - (j-i)/2, j - i + 1};
    }

    string longestPalindrome(string s) {
        int n = s.size();
        int bestI = -1;
        int bestLen = INT_MIN;
        for (int i=0; i<n; i++) {
            auto [start, len] = expandAround(s, i, i, n);
            if (len > bestLen) {
                bestI = start;
                bestLen = len;
            }
            if (i < n-1) {
                auto [start, len] = expandAround(s, i, i+1, n);
                if (len > bestLen) {
                    bestI = start;
                    bestLen = len;
                }
            }
        }
        
        return s.substr(bestI, bestLen);
    }
};
