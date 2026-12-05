static long long F[100'000][3];
class Solution {
public:
    long long minCost(int N, string colors, vector<vector<int>>& edges) {
        vector<vector<int>> connectivity(N);
        for (auto& e : edges) 
        {
            int const& V = e[0];
            int const& U = e[1];
            connectivity[V].push_back(U);
            connectivity[U].push_back(V);
        }
        vector<int> parent(N, -1), size(N, 1);
        vector<vector<int>> children(N);
        vector<int> order;
        order.reserve(N);
        stack<int> S;
        S.push(0);
        parent[0] = -2;
        while (!S.empty()) 
        {
            int const V = S.top(); S.pop();
            order.push_back(V);
            for (int U : connectivity[V])
                if (U != parent[V]) 
                {
                    parent[U] = V;
                    children[V].push_back(U);
                    S.push(U);
                }
        }
        for (int i = N - 1; i >= 0; --i) 
        {
            int V = order[i];
            for (int U : children[V]) 
                size[V] += size[U];
        }
        long long const INF = 1LL << 40;
        memset(F, 0, sizeof(F));
        //F[V][0]=Blue,no Red in subtree; F[V][1]=Red,connected; F[V][2]=Blue,Red deeper
        for (int i = N - 1; i >= 0; --i) 
        {
            int V = order[i];
            long long const current = size[V];
            F[V][0] = (colors[V] == 'B' ? 0 : current);
            for (int U : children[V]) 
                F[V][0] += F[U][0];
            F[V][1] = (colors[V] == 'R' ? 0 : current);
            for (int U : children[V]) 
                F[V][1] += min(F[U][0], F[U][1]);
            F[V][2] = (colors[V] == 'B' ? 0 : current);
            long long sum0 = 0, bestDelta = INF;
            for (int U : children[V]) 
            {
                sum0 += F[U][0];
                bestDelta = min(bestDelta, min(F[U][1], F[U][2]) - F[U][0]);
            }
            if (bestDelta < INF)
                F[V][2] += sum0 + bestDelta;
        }
        return min({ F[0][0], F[0][1], F[0][2] });
    }
};
