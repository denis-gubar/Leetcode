class Solution {
public:
    int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {
        int const N = grid.size(), M = grid[0].size();
        queue<int> Q;
        Q.push(1), Q.push(target[0]), Q.push(target[1]);
        vector<vector<bool>> visited(N, vector<bool>(M));
        visited[target[0]][target[1]] = true;
        array const dx{ -1, 0, 1, 0 };
        array const dy{ 0, 1, 0, -1, 0 };
        while (!Q.empty())
        {
            int const t = Q.front(); Q.pop();
            int const x = Q.front(); Q.pop();
            int const y = Q.front(); Q.pop();
            if (x < 0 || x == N || y < 0 || y == M)
                return t;
            for(int z = 0; z < 4; ++z)
                if (grid[x][y] & (1 << z))
                {
                    int const nx = x + dx[z];
                    int const ny = y + dy[z];
                    if (nx < 0 || nx == N || ny < 0 || ny == M)
                        return t;
                    if (!visited[nx][ny])
                    {
                        visited[nx][ny] = true;
                        Q.push(t + 1), Q.push(nx), Q.push(ny);
                    }
                }
        }
        return -1;
    }
};
