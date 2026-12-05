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
    int minOperations(vector<int>& nums, vector<int>& locked, int k) {
        int const N = nums.size();
        int const INF = 1 << 30;
        // min_unlocks_needed, min_swaps_needed for prefix nums[0..i-1]
        vector<pair<int, int>> dp(N + 1, { INF, INF });
        dp[0] = { 0, 0 };
        FenwickTree<int> FT(N + 1);
        for (int i = 1; i <= N; ++i)
        {
            int min_value = INF;
            int max_value = -INF;
            int current_locks = 0;
            int current_inversions = 0;
            fill(FT.tree.begin(), FT.tree.end(), 0);
            for (int j = i - 1; j >= 0; --j)
            {
                min_value = min(min_value, nums[j]);
                max_value = max(max_value, nums[j]);
                if (locked[j] == 1)
                    ++current_locks;
                current_inversions += FT.sum(nums[j]);
                FT.add(nums[j], 1);
                if (min_value == j + 1 && max_value == i)
                    if (dp[j].first != INF)
                    {
                        int required_unlocks = (j == i - 1) ? 0 : current_locks;
                        int total_unlocks = dp[j].first + required_unlocks;
                        int total_swaps = dp[j].second + current_inversions;
                        if (total_unlocks < dp[i].first)
                            dp[i] = { total_unlocks, total_swaps };
                        else if (total_unlocks == dp[i].first)
                            dp[i].second = min(dp[i].second, total_swaps);
                    }
            }
        }
        if (dp[N].first > k || dp[N].first == INF)
            return -1;
        return dp[N].first + dp[N].second;
    }
};
