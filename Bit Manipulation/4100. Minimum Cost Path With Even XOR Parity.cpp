static int const MAX_N = 100'000;
static int par[MAX_N + 1], parent[MAX_N + 1];
static long long costToPar[MAX_N + 1];
static long long F[MAX_N + 1][2];
class Solution {
public:
    int minActivationCost(vector<vector<int>>& edges, vector<int>& values)
    {
        int const N = values.size();
        vector<vector<pair<int, long long>>> connectivity(N);
        for (int i = 0; i < N - 1; ++i)
        {
            int const& U = edges[i][0], V = edges[i][1];
            long long const C = edges[i][2];
            connectivity[U].push_back({ V, C });
            connectivity[V].push_back({ U, C });
        }
        vector<int> valParity(N);
        for (int i = 0; i < N; ++i)
            valParity[i] = popcount((unsigned)values[i]) & 1;
        vector<int> order;
        order.reserve(N);
        queue<int> Q;
        Q.push(0);
        par[0] = valParity[0], parent[0] = -1;
        while (!Q.empty())
        {
            int const V = Q.front();
            Q.pop();
            order.push_back(V);
            for (auto [U, cost] : connectivity[V])
                if (U != parent[V])
                    parent[U] = V, costToPar[U] = cost, par[U] = par[V] ^ valParity[U], Q.push(U);
        }
        long long const INF = 1LL << 40;
        long long result = INF;
        for (int i = N - 1; i >= 0; --i)
        {
            int const V = order[i];
            F[V][0] = INF, F[V][1] = INF;
            F[V][par[V]] = 0;
            for (auto [child, cost] : connectivity[V])
            {
                if (child == parent[V]) continue;
                for (int p = 0; p <= 1; ++p)
                {
                    if (F[child][p] >= INF) continue;
                    int const target = p ^ valParity[V];
                    if (F[V][target] >= INF) continue;
                    long long const pathCost = F[child][p] + cost + F[V][target];
                    if (pathCost < result) 
                        result = pathCost;
                }
                for (int p = 0; p <= 1; ++p)
                    if (F[child][p] < INF)
                        F[V][p] = min(F[V][p], F[child][p] + cost);
            }
        }
        return result >= INF ? -1 : result;
    }
};
