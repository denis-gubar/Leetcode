static const int MAX_N = 1'500;
static int W[MAX_N + 1];
static int A[MAX_N + 1];
static int F[MAX_N + 1];
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int result = 0;
        memset(A, 0, sizeof(A));
        memset(W, 0, sizeof(W));
        memset(F, 0, sizeof(F));
        int const N = items.size();
        int minPrice = 1 << 30;
        for (int i = 0; i < N; ++i)
        {
            ++A[items[i][0]];
            minPrice = min(minPrice, items[i][1]);
        }
        for (int x = 1; x <= MAX_N; ++x)
            if (A[x])
                for (int y = x; y <= MAX_N; y += x)                
                    W[x] += A[y];
        vector<pair<int, int>> P;
        P.reserve(N);
        for (int i = 0; i < N; ++i)
            if (items[i][1] <= budget)
                P.emplace_back(items[i][1], W[items[i][0]]);
        int const M = P.size();
        sort(P.begin(), P.end());
        for (auto [price, count] : P)
            for (int i = budget; i >= 0; --i)
            {
                if (price > i)
                    break;
                F[i] = max(F[i], F[i - price] + count);
            }
        for (int i = budget, rest = 0; i >= 0; --i, ++rest)
            result = max(result, F[i] + rest / minPrice);
        return result;
    }
};
