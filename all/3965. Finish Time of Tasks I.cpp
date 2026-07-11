class Solution {
public:
    long long finishTime(int N, vector<vector<int>>& edges, vector<int>& baseTime) {
        vector<vector<int>> connectivity(N);
        for (int i = 0; i < N - 1; ++i)
        {
            int const& V = edges[i][0];
            int const& U = edges[i][1];
            connectivity[V].push_back(U);
        }
        auto dfs = [&](this const auto& self, int V) -> long long
            {
                if (connectivity[V].empty())
                    return baseTime[V];
                pair<long long, long long> P{ 1LL << 40, -1 };
                for (int U : connectivity[V])
                {
                    long long x = self(U);
                    P.first = min(P.first, x);
                    P.second = max(P.second, x);
                }
                return P.second + (P.second - P.first) + baseTime[V];
            };
        return dfs(0);
    }
};
