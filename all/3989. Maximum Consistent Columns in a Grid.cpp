static int F[251][251];
class Solution {
public:
    int maxConsistentColumns(vector<vector<int>>& grid, int LIMIT) {
        int const N = grid.size(), M = grid[0].size();
        vector<vector<bool>> C(M, vector<bool>(M, true));
        for(int i = 0; i < M; ++i)
            for (int j = i + 1; j < M; ++j)
            {
                for (int k = 0; k < N; ++k)
                    if (abs(grid[k][i] - grid[k][j]) > LIMIT)
                    {
                        C[i][j] = C[j][i] = false;
                        break;
                    }
            }
        memset(F, 0, sizeof(F));
        auto update = [](int& x, int value)
            {
                if (x < value)
                    x = value;
            };
        for(int i = 0; i < M; ++i)
            for (int k = 0; k <= i; ++k)
            {
                update(F[i + 1][k], F[i][k]);
                if (k == 0 || C[k - 1][i])
                    update(F[i + 1][i + 1], F[i][k] + 1);                    
            }
        int result = 0;
        for (int k = 0; k <= M; ++k)
            update(result, F[M][k]);
        return result;
    }
};
