using DoubleMask = pair<unsigned long long, unsigned long long>;
static DoubleMask operator^ (DoubleMask const& a, DoubleMask const& b)
{
    return { a.first ^ b.first, a.second ^ b.second };
}
class Solution {
public:
    struct Query
    {
        int L;
        int R;
        int id;
        bool operator< (Query const& other) const
        {
            return R < other.R;
        }
    };
    struct Node
    {
        int distinctCount;
        DoubleMask xorSum;
    };
    struct SegmentTree {
        int N;
        vector<Node> tree;
        SegmentTree(int size)
        {
            N = size;
            tree.assign(4 * N, { 0, {0ULL, 0ULL} });
        }
        void update(int node, int start, int end, int pos, int value, DoubleMask xorValue)
        {
            if (start == end)
            {
                tree[node].distinctCount += value;
                tree[node].xorSum = tree[node].xorSum ^ xorValue;
                return;
            }
            int mid = start + (end - start) / 2;
            if (pos <= mid)
                update(2 * node, start, mid, pos, value, xorValue);
            else
                update(2 * node + 1, mid + 1, end, pos, value, xorValue);
            tree[node].distinctCount = tree[2 * node].distinctCount + tree[2 * node + 1].distinctCount;
            tree[node].xorSum = tree[2 * node].xorSum ^ tree[2 * node + 1].xorSum;
        }
        Node query(int node, int start, int end, int l, int r)
        {
            if (r < start || end < l) 
                return { 0, {0ULL, 0ULL} };
            if (l <= start && end <= r)
                return tree[node];
            int mid = start + (end - start) / 2;
            Node left = query(2 * node, start, mid, l, r);
            Node right = query(2 * node + 1, mid + 1, end, l, r);
            return { left.distinctCount + right.distinctCount, left.xorSum ^ right.xorSum };
        }
        void update(int pos, int value, DoubleMask xorValue)
        {
            update(1, 0, N - 1, pos, value, xorValue);
        }
        Node query(int l, int r)
        {
            return query(1, 0, N - 1, l, r);
        }
    };
    vector<bool> validSubarrays(vector<int>& nums, int K, vector<vector<int>>& queries) {
        int const N = nums.size(), Q = queries.size();
        vector<bool> result(Q);
        unsigned long long seed1 = chrono::steady_clock::now().time_since_epoch().count();
        mt19937_64 rng1(seed1);
        unsigned long long seed2 = chrono::steady_clock::now().time_since_epoch().count();
        mt19937_64 rng2(seed2);
        unordered_map<int, DoubleMask> masks;
        for (int x : nums)
            if (masks.find(x) == masks.end())
                masks[x] = { rng1(), rng2() };
        vector<Query> QF(Q);
        for (int q = 0; q < Q; ++q)
            QF[q] = { queries[q][0], queries[q][1], q };
        sort(QF.begin(), QF.end());
        unordered_map<int, int> M;
        int right = 0;
        SegmentTree ST(N);
        DoubleMask const zeroSum{};
        for (int i = 0; i < Q; ++i)
        {
            int const& q = QF[i].id;
            while (right <= QF[i].R)
            {
                int const& value = nums[right];
                DoubleMask const mask = masks[value];
                if (M.find(value) != M.end())
                {
                    int prev = M[value];
                    ST.update(prev, -1, zeroSum);
                }
                ST.update(right, 1, mask);
                M[value] = right;
                ++right;
            }
            Node nodeResult = ST.query(QF[i].L, QF[i].R);
            result[q] = nodeResult.distinctCount == K && nodeResult.xorSum == zeroSum;
        }
        return result;
    }
};
