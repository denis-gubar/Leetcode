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
    int reversePairs(vector<int>& nums) {
		int result = 0;
        int const N = nums.size();
        vector<int> A(nums);
        sort(A.begin(), A.end());
		FenwickTree<int> FT(N);
		for (int j = 0; j < N; ++j)
		{
			int iPos = upper_bound(A.begin(), A.end(), 2LL * nums[j]) - A.begin();
			result += FT.sum(iPos, N);
			int jPos = lower_bound(A.begin(), A.end(), nums[j]) - A.begin();
			FT.add(jPos, 1);
		}
		return result;
    }
};
