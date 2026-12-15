class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        std::vector<std::pair<size_t, size_t>> dir = {{0,1}, {0,-1}, {1,0}, {-1,0}};
        auto m = land.size(), n = land[0].size();
        std::vector<std::vector<int>> farmland;

        auto bfs = [&](size_t start_x, size_t start_y) {
            std::deque<std::pair<size_t, size_t>> q;
            q.push_back({start_x, start_y});
            std::vector<int> coords(4, 0);
            coords[0] = (int)start_x;
            coords[1] = (int)start_y;
            coords[2] = (int)start_x;
            coords[3] = (int)start_y;

            while (!q.empty()) {
                auto [top_x, top_y] = q.front(); q.pop_front();
                coords[2] = std::max(coords[2], (int)top_x);
                coords[3] = std::max(coords[3], (int)top_y);
                for (size_t i = 0; i < 4; ++i) {
                    auto new_x = top_x + dir[i].first;
                    auto new_y = top_y + dir[i].second;
                    if (new_x < m && new_y < n && land[new_x][new_y] != 0) {
                        land[new_x][new_y] = 0;
                        q.push_back({new_x, new_y});
                    }
                }
            }

            farmland.emplace_back(coords);

        };


        for (size_t x = 0; x < m; ++x) for (size_t y = 0; y < n; ++y) if (land[x][y]!=0) bfs(x,y);       

        return farmland;
    }
};
