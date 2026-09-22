class Solution {
public:
    int minCost(vector<vector<int>>& grid, int K) {
        int const N = grid.size(), M = grid[0].size();
        if (N == 1 && M == 1)
            return grid[0][0];
        // Up, Right, Down, Left
        array const dx = { -1, 0, 1, 0 };
        array const dy = { 0, 1, 0, -1 };
        int const INF = 1 << 30;
        // D[x][y][dir][turns]
        vector<vector<vector<vector<int>>>> D(N, vector<vector<vector<int>>>(M, vector<vector<int>>(4, vector<int>(K + 1, INF))));
        // {cost, x, y, dir, turns}
        priority_queue<tuple<int, int, int, int, int>,
            vector<tuple<int, int, int, int, int>>,
            greater<tuple<int, int, int, int, int>>> PQ;
        for (int z = 0; z < 4; ++z)
        {
            int const nx = 0 + dx[z];
            int const ny = 0 + dy[z];
            if (nx >= 0 && nx < N && ny >= 0 && ny < M)
            {
                int next_cost = grid[0][0] + grid[nx][ny];
                D[nx][ny][z][0] = next_cost;
                PQ.push({ next_cost, nx, ny, z, 0 });
            }
        }
        while (!PQ.empty())
        {
            auto [current_cost, r, c, z, t] = PQ.top();
            PQ.pop();
            if (current_cost > D[r][c][z][t]) continue;
            if (r == N - 1 && c == M - 1)
                return current_cost;
            for (int nz = 0; nz < 4; ++nz)
            {
                int const nx = r + dx[nz];
                int const ny = c + dy[nz];
                if (nx >= 0 && nx < N && ny >= 0 && ny < M)
                {
                    int nt = t + (z == nz ? 0 : 1);
                    if (nt <= K)
                    {
                        int next_cost = current_cost + grid[nx][ny];
                        if (next_cost < D[nx][ny][nz][nt])
                        {
                            D[nx][ny][nz][nt] = next_cost;
                            PQ.push({ next_cost, nx, ny, nz, nt });
                        }
                    }
                }
            }
        }
        return -1;
    }
};
