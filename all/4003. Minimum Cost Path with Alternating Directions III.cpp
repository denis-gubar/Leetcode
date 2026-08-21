static long long F[100'000][2];
class Solution {
public:
    long long minCost(int N, int M, vector<vector<int>>& penalty) {
        memset(F, 60, sizeof(F));
        long long const INF = F[0][0];
        int const NM = N * M;
        //up, left, down, right
        array const dx{ -1, 0, 1, 0 };
        array const dy{ 0, -1, 0, 1 };
        set<pair<long long, pair<int, int>>> S;        
        auto update = [&S](int pos, int parity, long long value) -> void
            {
                if (F[pos][parity] > value)
                {
                    if (auto it = S.find({ F[pos][parity], {pos, parity} }); it != S.end())
                        S.erase(it);
                    F[pos][parity] = value;
                    S.insert({ F[pos][parity], {pos, parity} });
                }
            };
        update(0, 0, 1LL);
        while (!S.empty())
        {
            pair<long long, pair<int, int>> const P = *S.begin();
            S.erase(S.begin());
            int const& pos = P.second.first;
            int const& parity = P.second.second;
            int const x = pos / M, y = pos % M;
            update(pos, 1 - parity, F[pos][parity] + penalty[x][y]);
            for (int z = 0; z < 4; ++z)
            {
                int const nx = x + dx[z];
                int const ny = y + dy[z];
                if (nx >= 0 && nx < N && ny >= 0 && ny < M)
                {
                    int const npos = nx * M + ny;
                    if ((parity == 0) == (z > 1))
                        update(npos, 1 - parity, F[pos][parity] + (nx + 1) * (ny + 1));
                    else
                        update(npos, 1 - parity, F[pos][parity] + (nx + 1) * (ny + 1) + penalty[x][y]);
                }
            }
        }
        return min(F[NM - 1][0], F[NM - 1][1]);
    }
};
