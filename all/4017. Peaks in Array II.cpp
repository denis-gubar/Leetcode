class Solution {
public:
	struct Node {
		long long total_zeros_subarrays;
		int length;
		int left;
		int right;
	};
	struct SegmentTree {
		int N;
		vector<Node> tree;
        Node merge(const Node& left, const Node& right) {
            Node result;
            result.length = left.length + right.length;
            if (left.left == left.length)
                result.left = left.length + right.left;
            else
                result.left = left.left;
            if (right.right == right.length)
                result.right = right.length + left.right;
            else
                result.right = right.right;
            result.total_zeros_subarrays = left.total_zeros_subarrays + right.total_zeros_subarrays + (1LL * left.right * right.left);
            return result;
        }
		void build(int node, int start, int end) {
			if (start == end)
			{
				tree[node] = { 1, 1, 1, 1 };
				return;
			}
			int mid = start + (end - start) / 2;
			build(2 * node, start, mid);
			build(2 * node + 1, mid + 1, end);
			tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
		}
        void update(int node, int start, int end, int pos, int val) {
            if (start == end) 
			{
                if (val == 0)
                    tree[node] = { 1, 1, 1, 1 };
                else
                    tree[node] = { 0, 1, 0, 0 };
                return;
            }
            int mid = start + (end - start) / 2;
            if (pos <= mid)
                update(2 * node, start, mid, pos, val);
            else
                update(2 * node + 1, mid + 1, end, pos, val);
            tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
        }
        Node query(int node, int start, int end, int l, int r) {
            if (r < start || end < l)
                return { 0, 0, 0, 0 };
            if (l <= start && end <= r)
                return tree[node];
            int mid = start + (end - start) / 2;
            Node left = query(2 * node, start, mid, l, r);
            Node right = query(2 * node + 1, mid + 1, end, l, r);
            if (left.length == 0) return right;
            if (right.length == 0) return left;
            return merge(left, right);
        }
		SegmentTree(int N): N(N)
		{
			tree.resize(4 * N);
			build(1, 0, N - 1);
		}
		void update(int pos, int val)
		{
			update(1, 0, N - 1, pos, val);
		}
		long long query(int l, int r)
		{
			int const length = r - l + 1;
			if (length < 3)
				return 0;
			long long result = 1LL * length * (length + 1) / 2;
			result -= length + (length - 1);
			Node inner = query(1, 0, N - 1, l + 1, r - 1);
			result -= inner.total_zeros_subarrays;
			return result;
		}
	};
    vector<long long> countOfPeaks(vector<int>& nums, vector<vector<int>>& queries) {
        int const N = nums.size(), Q = queries.size();
		vector<long long> result;
		result.reserve(Q);
		SegmentTree ST(N);
		vector<bool> peaks(N);
		for (int i = 1; i < N - 1; ++i)
			if (nums[i - 1] < nums[i] && nums[i] > nums[i + 1])
				peaks[i] = true, ST.update(i, true);
		for (int q = 0; q < Q; ++q)
		{
			int const& type = queries[q][0];
			if (type == 1)
			{
				int const& L = queries[q][1];
				int const& R = queries[q][2];
				result.push_back(ST.query(L, R));
				continue;
			}
			int const& index = queries[q][1];
			int const& val = queries[q][2];
			nums[index] = val;
			for (int i = index - 1; i <= index + 1; ++i)
				if (i > 0 && i < N - 1)
				{
					bool newPeak = (nums[i - 1] < nums[i] && nums[i] > nums[i + 1]);
					if (newPeak != peaks[i])
						peaks[i] = newPeak, ST.update(i, newPeak);
				}
		}
		return result;

    }
};
