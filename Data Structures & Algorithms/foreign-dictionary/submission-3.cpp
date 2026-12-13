class Solution {
public:
    string foreignDictionary(vector<string>& words) {
        unordered_map<char, unordered_set<char>> adj;

        for (char c: words[0]) {
            adj[c];
        }

        for (int i=0; i<words.size()-1; i++) {
            const string& w1 = words[i];
            const string& w2 = words[i+1];

            for (char c: w2) {
                adj[c];
            }

            int m = w1.size(), n = w2.size();
            int smaller = min(m,n);
            int j = 0;
            while (j < smaller && w1[j] == w2[j]) {
                j++;
            }
            if (j < smaller) {
                // add directed edge from w1[j] to w2[j]
                adj[w1[j]].insert(w2[j]);
            }
            else {
                if (m > n) return "";
            }
        }

        unordered_map<char,int> states;

        for (auto item: adj) {
            states[item.first] = 0; // unvisited
        }

        string res = "";

        for (auto item: adj) {
            char curr_char = item.first;
            if (states[curr_char] == 0) {
                // dfs from here
                stack<char> stk;
                stk.push(curr_char);
                states[curr_char] = 1; // visiting

                while (!stk.empty()) {
                    char c = stk.top();
                    bool neighbors_done = true;
                    for (char neigh: adj[c]) {
                        if (states[neigh] == 0) {
                            stk.push(neigh);
                            states[neigh] = 1;
                            neighbors_done = false;
                        }
                        else if (states[neigh] == 1) return "";
                    }
                    if (neighbors_done) {
                        states[c] = 2; // visited
                        stk.pop();
                        res.push_back(c);
                    }
                }
            }
        }

        reverse(res.begin(), res.end());

        return res;
    }
};
