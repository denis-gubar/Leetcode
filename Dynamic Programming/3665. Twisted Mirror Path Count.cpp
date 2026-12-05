static int const MOD = 1'000'000'007;
static int F[500][500];
class Solution
{
public:
    int uniquePaths(vector<vector<int>>& grid)
    {
        int const N = grid.size(), M = grid[0].size();
        memset(F, 0, sizeof(F));
        F[0][0] = 1;
        auto add = [](int& x, int value) -> void
            {
                x += value;
                if (x >= MOD)
                    x -= MOD;
            };
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < M; ++j)
            {
                if (F[i][j] == 0) continue;
                int ni = i, nj = j + 1, dir = 0;
                auto calc = [&]() -> void
                    {
                        while (ni < N && nj < M)
                        {
                            if (grid[ni][nj] == 0)
                            {
                                add(F[ni][nj], F[i][j]);
                                break;
                            }
                            if (dir == 0)
                                ++ni, dir = 1;
                            else
                                ++nj, dir = 0;
                        }
                    };
                calc();
                ni = i + 1, nj = j, dir = 1;
                calc();
            }
        return F[N - 1][M - 1];
    }
};
