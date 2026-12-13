class Solution {
public:
    string foreignDictionary(vector<string>& words) {
        unordered_map<char, unordered_set<char>> adj;
        unordered_map<char, int> indegree;

        for (char c: words[0]) {
            adj[c];
            indegree[c];
        }

        for (int i=0; i<words.size()-1; i++) {
            const string& w1 = words[i];
            const string& w2 = words[i+1];

            for (char c: w2) {
                adj[c];
                indegree[c];
            }

            int m = w1.size(), n = w2.size();
            int smaller = min(m,n);
            int j = 0;
            while (j < smaller && w1[j] == w2[j]) {
                j++;
            }
            if (j < smaller) {
                // add directed edge from w1[j] to w2[j]
                if (adj[w1[j]].insert(w2[j]).second) 
                    indegree[w2[j]]++;
            }
            else {
                if (m > n) return "";
            }
        }

        queue<char> bfs_q;
        for (auto& item: indegree) {
            if (item.second == 0) {
                bfs_q.push(item.first);
            }
        }

        string res = "";

        while (!bfs_q.empty()) {
            char c = bfs_q.front();
            bfs_q.pop();
            res.push_back(c);
            for (char neigh: adj[c]) {
                indegree[neigh]--;
                if (indegree[neigh] == 0) bfs_q.push(neigh);
            }
        }

        for (auto& item: indegree) {
            if (item.second != 0) return "";
        }

        return res;
    }
};
