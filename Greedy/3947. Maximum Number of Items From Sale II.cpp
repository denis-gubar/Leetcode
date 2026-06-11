static const int MAX_N = 100'000;
static int W[MAX_N + 1];
static int A[MAX_N + 1];
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        memset(A, 0, sizeof(A));
        memset(W, 0, sizeof(W));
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
            if (items[i][1] <= budget && W[items[i][0]] > 1)
                P.emplace_back(items[i][1], W[items[i][0]]);
        int const M = P.size();
        sort(P.begin(), P.end());
        int result = budget / minPrice;
        int current = 0;
        for (auto [price, count] : P)
        {
            for (int k = 1; k < count; ++k)
            {
                if (price > budget)
                    break;
                current += 2;
                budget -= price;
                result = max(result, current + budget / minPrice);
            }
            if (price > budget)
                break;
        }
        return result;
    }
};

