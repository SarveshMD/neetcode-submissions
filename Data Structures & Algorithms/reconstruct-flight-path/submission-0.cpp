class Solution {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        unordered_map<string, priority_queue<string, vector<string>, greater<string>>> adj;

        for (const vector<string>& ticket: tickets) {
            const string& from = ticket[0];
            const string& to = ticket[1];

            adj[from].push(to);
        }

        vector<string> res_reversed;
        stack<string> dfs_stack;
        dfs_stack.push("JFK");
        
        while (!dfs_stack.empty()) {
            string curr = dfs_stack.top();
            if (adj[curr].empty()) {
                res_reversed.push_back(curr);
                dfs_stack.pop();
            }
            else {
                string next = adj[curr].top();
                adj[curr].pop();
                dfs_stack.push(next);
                
            }
        }

        reverse(res_reversed.begin(), res_reversed.end());
        
        return res_reversed;
    }
};
