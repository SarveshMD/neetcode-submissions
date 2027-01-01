class Solution {
public:
    int dfs(string& s, string& t, vector<char>& curr, int idx, vector<unordered_map<string, int>>& vector_of_hashmaps) {
        std::string curr_str(curr.begin(), curr.end());
        if (idx >= s.size()) {
            if (curr_str == t) return 1;
            else return 0;
        }

        if (vector_of_hashmaps[idx].contains(curr_str)) {
            return vector_of_hashmaps[idx][curr_str];
        }


        int res = 0;
        
        curr.push_back(s[idx]);
        res += dfs(s, t, curr, idx+1, vector_of_hashmaps);
        curr.pop_back();
        res += dfs(s, t, curr, idx+1, vector_of_hashmaps);

        vector_of_hashmaps[idx][curr_str] = res;
        return res;
    }

    int numDistinct(string s, string t) {
        vector<char> curr;
        vector<unordered_map<string, int>> vector_of_hashmaps(s.size()+1, unordered_map<string,int>());

        return dfs(s, t, curr, 0, vector_of_hashmaps);
    }
};
