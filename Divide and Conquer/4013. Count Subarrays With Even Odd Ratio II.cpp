static long long F[100'001];
class Solution {
public:
	template<typename T>
	struct FenwickTree
	{
		FenwickTree(size_t N) : N(N)
		{
			tree.assign(N, {});
		}
		FenwickTree(vector<T> const& A) : FenwickTree(A.size())
		{
			for (size_t position = 0; position < N; ++position)
				add(position, A[position]);
		}
		void add(size_t position, T value)
		{
			for (size_t x = position; x < N; x |= x + 1)
				tree[x] += value;
		}
		// [0; position]
		T sum(size_t position)
		{
			T result{};
			for (size_t x = position; x > 0; x &= x - 1)
				result += tree[x - 1];
			return result;
		}
		// [left; right)
		T sum(size_t left, size_t right)
		{
			return sum(right) - sum(left);
		}
		size_t N;
		vector<T> tree;
	};
    long long countRatioSubarrays(vector<int>& nums, int a, int b) {
        int k = gcd(a, b);
        a /= k, b /= k;
        F[0] = 0;
        int const N = nums.size();
        for (int i = 0; i < N; ++i)
            F[i + 1] = F[i] + (nums[i] % 2 == 0 ? -b : a);
		vector<pair<long long, int>> P(N + 1);
		for (int i = 0; i <= N; ++i)
			P[i] = { F[i], i };
		sort(P.begin(), P.end());
		vector<int> R(N + 1);
		int currentRank = 1;
		R[P[0].second] = currentRank;
		for (int i = 1; i <= N; ++i)
		{
			if (P[i].first != P[i - 1].first)
				++currentRank;
			R[P[i].second] = currentRank;
		}
		FenwickTree<int> FT(currentRank + 1);
		long long result = 0;
		for (int i = 0; i <= N; ++i)
		{
			result += FT.sum(R[i] + 1);
			FT.add(R[i], 1);
		}
		return result;
    }
};
