class Solution {
public:
    template<typename T>
    struct MaxFenwickTree
    {
        MaxFenwickTree(size_t N, T inf) : N(N), INF(inf)
        {
            tree.assign(N, inf);
        }
        void update(size_t position, T value)
        {
            for (size_t x = position; x < N; x |= x + 1)
                tree[x] = max(tree[x], value);
        }
        // Returns max value in range [0; position)
        T query(size_t position)
        {
            T result = INF;
            for (size_t x = position; x > 0; x &= x - 1)
                result = max(result, tree[x - 1]);
            return result;
        }
        size_t N;
        T INF;
        vector<T> tree;
    };
    long long maxEarnings(vector<vector<int>>& meetings) {
        vector<int> X;
        X.reserve(meetings.size() * 2);
        for (vector<int> const& m : meetings)
            X.push_back(m[0]), X.push_back(m[1]);
        sort(X.begin(), X.end());
        X.resize(unique(X.begin(), X.end()) - X.begin());
        int const N = X.size();
        long long INF = -(1LL << 40);
        MaxFenwickTree<long long> FT(N + 1, INF);
        sort(meetings.begin(), meetings.end(), [](vector<int> const& a, vector<int> const& b)
            {
                return a[0] < b[0];
            });
        long long result = 0;
        for (vector<int> const& m : meetings)
        {
            int const& start = m[0];
            int const& end = m[1];
            int const& revenue = m[2];
            size_t start_pos = lower_bound(X.begin(), X.end(), start) - X.begin();
            size_t end_pos = lower_bound(X.begin(), X.end(), end) - X.begin();
            long long current = revenue;
            current = max(current, revenue + start + FT.query(start_pos + 1));
            result = max(result, current);
            FT.update(end_pos, current - end);
        }
        return result;
    }
};
