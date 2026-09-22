class Solution {
public:
    vector<vector<int>> cyclicShift(int N, vector<vector<int>>& grid, vector<int>& rowShift, vector<int>& colShift) {
        vector<vector<int>> A(grid);
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                A[i][(j - rowShift[i] + N) % N] = grid[i][j];
        vector<vector<int>> result(grid);
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                result[(i - colShift[j] + N) % N][j] = A[i][j];
        return result;
    }
};
