static long long A[100'001];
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
		// [0; position)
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
	int getCompressedIdx(vector<long long> const& coords, long long value)
	{
		return lower_bound(coords.begin(), coords.end(), value) - coords.begin();
	}
	long long distantSubarrays(vector<int>& nums, int goal, int k) {
		int N = nums.size();
		A[0] = 0;
		for (int i = 0; i < N; ++i)
			A[i + 1] = A[i] + nums[i];
		vector<long long> X;
		X.reserve(3 * N + 3);
		for (int i = 0; i <= N; ++i)
		{
			X.push_back(A[i]);
			X.push_back(A[i] - goal - k);
			X.push_back(A[i] - goal + k);
		}
		sort(X.begin(), X.end());
		X.erase(unique(X.begin(), X.end()), X.end());
		FenwickTree<int> FT(X.size() + 1);
		long long result = 0;
		FT.add(getCompressedIdx(X, 0), 1);
		for (int j = 1; j <= N; ++j)
		{
			long long const& current = A[j];
			long long upperLimit = current - goal - k;
			int upperIdx = getCompressedIdx(X, upperLimit);
			result += FT.sum(upperIdx + 1);
			long long lowerLimit = current - goal + k;
			int lowerIdx = getCompressedIdx(X, lowerLimit);
			result += FT.sum(lowerIdx, X.size());
			if (lowerIdx <= upperIdx)
				result -= FT.sum(lowerIdx, upperIdx + 1);
			FT.add(getCompressedIdx(X, current), 1);
		}
		return result;
	}
};
