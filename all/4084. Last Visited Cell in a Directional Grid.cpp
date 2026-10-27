class Solution {
public:
    vector<int> lastVisitedCell(vector<vector<char>>& grid) {
        int const N = grid.size(), M = grid[0].size();
        array const dx{ -1, 0, 1, 0 };
        array const dy{ 0, 1, 0, -1 };
        unordered_map<char, int> X = { { 'U', 0 }, { 'R', 1 }, { 'D', 2 }, { 'L', 3 } };
        int x = 0, y = 0;
        while (true)
        {
            char c = grid[x][y];
            grid[x][y] = '$';
            int z = X[c];
            int nx = x + dx[z];
            int ny = y + dy[z];
            if (nx >= 0 && nx < N && ny >= 0 && ny < M && grid[nx][ny] != '$')
                x = nx, y = ny;
            else
                break;
        }
        return {x, y};
    }
};
