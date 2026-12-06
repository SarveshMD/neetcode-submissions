class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        
        vector<int> dist(n, INT_MAX); // {dest, cost}
        dist[k-1] = 0;

        for (int i=0; i<n-1; i++) { // relax N-1 times
            for (auto edge: times) {
                int u = edge[0], v = edge[1], t = edge[2];
                if (dist[u-1] != INT_MAX) dist[v-1] = min(dist[v-1], t + dist[u-1]);
            }
        }

        int minTime = -1;
        for (int i=0; i<n; i++) {
            cout << dist[i] << " ";
            if (i == k-1) continue;
            minTime = max(minTime, dist[i]);
        }
        
        return minTime != INT_MAX ? minTime : -1;
    }
};
