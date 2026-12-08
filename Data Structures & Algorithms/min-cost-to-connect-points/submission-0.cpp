struct Edge {
    int w;
    int u;
    int v;
};

struct DSU {
    vector<int> parent, sz;

    DSU(int n): parent(n), sz(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        vector<Edge> edges;

        for (int i=0; i<n; i++) {
            for (int j=0; j<n; j++) {
                if (i == j) continue;
                const vector<int>& u = points[i];
                const vector<int>& v = points[j];
                int cost = abs(u[0] - v[0]) + abs(u[1] - v[1]);
                edges.push_back({cost, i, j});
            }
        }

        sort(edges.begin(), edges.end(), [](auto& a, auto& b) {
            return a.w < b.w;
        });

        int cost = 0;
        int mst_edges = 0;

        DSU union_find(n);

        for (Edge& edge: edges) {
            if (mst_edges >= n-1) break;
            bool united = union_find.unite(edge.u, edge.v);
            if (united) {
                cost += edge.w;
                mst_edges++;
            }
        }

        return cost;
    }
};
