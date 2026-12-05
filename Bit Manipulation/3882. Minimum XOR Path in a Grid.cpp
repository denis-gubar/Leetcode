class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        int const N = grid.size(), M = grid[0].size();
        short int result = 1024;
        vector<vector<unordered_set<short int>>> S(N, vector<unordered_set<short int>>(M));
        S[0][0].insert(grid[0][0]);
        for(int i = 0; i < N; ++i)
            for (int j = 0; j < M; ++j)
            {
                for (short int value : S[i][j])
                {
                    if (i < N - 1)
                        S[i + 1][j].insert(grid[i + 1][j] ^ value);
                    if (j < M - 1)
                        S[i][j + 1].insert(grid[i][j + 1] ^ value);
                }
            }
        for (short int value : S[N - 1][M - 1])
            result = min(result, value);
        return result;
    }
};
