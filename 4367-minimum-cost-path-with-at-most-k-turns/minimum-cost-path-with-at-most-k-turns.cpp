class Solution {
public:

    struct PairHash {
        std::size_t operator()(const std::pair<int, int>& p) const noexcept {
            std::size_t h1 = std::hash<int>{}(p.first);
            std::size_t h2 = std::hash<int>{}(p.second);
            // Combine hashes using a standard Boost-style mixing formula
            return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
        }
    };

    int minCost(vector<vector<int>>& grid, int k) {
        using State = std::tuple<int, int, int, int, int>; // weight, turns_left, x, y, prev
        std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
        std::unordered_set<std::pair<int, int>, PairHash> visited;
        
        int m = grid.size(), n = grid[0].size();
        int dx[4] = {0, 1, 0, -1};   
        int dy[4] = {1, 0, -1, 0};        
        pq.push({grid[0][0], k, 0, 0, -1});
    
        while(!pq.empty()) {
            auto &top = pq.top();
            
            int weight = std::get<0>(top), turns_left = std::get<1>(top), x = std::get<2>(top), y = std::get<3>(top), prev = std::get<4>(top);
            pq.pop();
            
            std::pair<int, int> key = {x * n + y, turns_left * 5 + (prev + 1)};
            if (visited.contains(key)) continue;
            visited.insert(key);

            if (x == m - 1 && y == n - 1) {
                return weight;
            }

        
            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (nx < 0 || ny < 0 || nx >= m || ny >= n) continue;
                int nt = turns_left - (prev != -1 && prev != d);  
                if (nt < 0) continue;
                pq.push({weight + grid[nx][ny], nt, nx, ny, d});
            }
        }

        return -1;
    }
};
