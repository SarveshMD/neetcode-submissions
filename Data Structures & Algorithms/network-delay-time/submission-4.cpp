class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        priority_queue<pair<int, int>, vector<pair<int,int>>, greater<pair<int,int>>> pq; // { cost , node }
        vector<int> dist(n+1, 1e9);

        vector<vector<pair<int,int>>> adj(n+1);

        for (const auto& edge: times) {
            adj[edge[0]].push_back({edge[1],edge[2]});
        }

        dist[k] = 0;
        pq.push({0, k});

        while (!pq.empty()) {
            auto [curr_cost, curr_node] = pq.top();
            pq.pop();

            for (auto [v, t]: adj[curr_node]) {
                if (dist[curr_node] + t < dist[v]) {
                    dist[v] = dist[curr_node] + t;
                    pq.push({dist[v], v});
                }
            }
        }

        int minTime = *max_element(dist.begin() + 1, dist.end());
        return minTime != (int)1e9 ? minTime : -1;
    }
};
