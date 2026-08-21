static int const MOD = 1'000'000'007;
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
    int subarraysWithMoreOnesThanZeroes(vector<int>& nums) {
        long long result = 0;
        int const N = nums.size();
		FenwickTree<int> FT(2 * N + 1);
        int balance = 0;
		int const pos = balance + N;
		FT.add(pos, 1);
		for (int i = 0; i < N; ++i)
		{
			balance += 2 * nums[i] - 1;
			int const pos = balance + N;
			result += FT.sum(pos);
			FT.add(pos, 1);
		}
        return result % MOD;
    }
};
