class Solution {
public:
    struct Node {
        int total_product = 1;
        long long prefix_counts[5] = { 0 };
    };

    struct SegmentTree {
        int N;
        vector<Node> tree;
        int MOD = 5;
        Node merge(Node const& L, Node const& R) 
        {
            Node result;
            result.total_product = (L.total_product * R.total_product) % MOD;
            for (int k = 0; k < MOD; ++k) 
            {
                result.prefix_counts[k] += L.prefix_counts[k];
                int x = (L.total_product * k) % MOD;
                result.prefix_counts[x] += R.prefix_counts[k];
            }
            return result;
        }
        void build(const vector<int>& arr, int node, int start, int end) 
        {
            if (start == end) 
            {
                int val = (arr[start] % MOD + MOD) % MOD;
                tree[node].total_product = val;
                tree[node].prefix_counts[val] = 1;
                return;
            }
            int mid = start + (end - start) / 2;
            build(arr, 2 * node, start, mid);
            build(arr, 2 * node + 1, mid + 1, end);
            tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
        }
        void update(int node, int start, int end, int idx, int value) {
            if (start == end) 
            {
                int val = (value % MOD + MOD) % MOD;
                tree[node] = {};
                tree[node].total_product = val;
                tree[node].prefix_counts[val] = 1;
                return;
            }
            int mid = start + (end - start) / 2;
            if (idx <= mid)
                update(2 * node, start, mid, idx, value);
            else
                update(2 * node + 1, mid + 1, end, idx, value);
            tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
        }
        Node query(int node, int start, int end, int l, int r) {
            if (r < start || end < l)
                return {};
            if (l <= start && end <= r)
                return tree[node];
            int mid = start + (end - start) / 2;
            Node leftResult = query(2 * node, start, mid, l, r);
            Node rightResult = query(2 * node + 1, mid + 1, end, l, r);
            return merge(leftResult, rightResult);
        }
        SegmentTree(vector<int> const& nums, int K) 
        {
            MOD = K;
            N = nums.size();
            tree.resize(4 * N);
            build(nums, 1, 0, N - 1);
        }
        void update(int idx, int value) 
        {
            update(1, 0, N - 1, idx, value);
        }
        long long query(int l, int r, int x) 
        {
            return query(1, 0, N - 1, l, r).prefix_counts[x];
        }
    };
    vector<int> resultArray(vector<int>& nums, int k, vector<vector<int>>& queries) {
        SegmentTree ST(nums, k);
        int const N = nums.size(), Q = queries.size();
        vector<int> result(Q);
        for (int q = 0; q < Q; ++q)
        {
            int const& INDEX = queries[q][0];
            int const& VALUE = queries[q][1];
            int const& START = queries[q][2];
            int const& X = queries[q][3];
            ST.update(INDEX, VALUE);
            result[q] = ST.query(START, N - 1, X);
        }
        return result;
    }
};
