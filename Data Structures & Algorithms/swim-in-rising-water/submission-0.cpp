class Solution {
public:
    struct PqItem
    {
        int path_cost;        // max cost of the path this item took
        int dist;             // (i+j) of that item
        pair<int, int> index; // index of that item (i,j)
    };
    
    struct ComparePqItem
    {
        bool operator()(const PqItem &a, const PqItem &b)
        {
            if (a.path_cost != b.path_cost)
                return a.path_cost > b.path_cost; // lower comes out first
            return a.dist < b.dist;               // higher comes out first
        }
    };

    const vector<pair<int, int>>
        directions = {
            {-1, 0},
            {1, 0},
            {0, -1},
            {0, 1}};

    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();

        priority_queue<PqItem, vector<PqItem>, ComparePqItem> pq;
        pair<int, int> destination = {n - 1, n - 1};

        auto best = vector<vector<int>>(n, vector<int>(n, INT_MAX));

        best[0][0] = grid[0][0];

        pq.push({best[0][0], 0, {0, 0}});

        while (!pq.empty())
        {
            auto curr_item = pq.top();
            pq.pop();

            auto [ui, uj] = curr_item.index;
            if (curr_item.path_cost != best[ui][uj])
                continue;

            if (curr_item.index == destination)
            {
                return curr_item.path_cost;
            }

            for (auto [di, dj] : directions)
            {
                int vi = ui + di;
                int vj = uj + dj;
                if (vi >= 0 && vj >= 0 && vi < n && vj < n)
                {
                    int next_cost = max(grid[vi][vj], curr_item.path_cost);
                    if (next_cost < best[vi][vj])
                    {
                        best[vi][vj] = next_cost;
                        pq.push({next_cost, (vi + vj), {vi, vj}});
                    }
                }
            }
        }

        return -1;
    }
};
