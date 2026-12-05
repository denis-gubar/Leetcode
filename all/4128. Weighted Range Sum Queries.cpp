class Solution {
public:
    template<typename T>
    struct FenwickTree
    {
        FenwickTree(size_t N) : N(N)
        {
            tree.assign(N, {});
        }
        template<typename TT>
        FenwickTree(vector<TT> const& A) : FenwickTree(A.size())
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
    vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries) {
        int const N = nums.size();
        int const Q = queries.size();
        // FT1 stores nums[i]
        // FT2 stores (i+1) * nums[i]
        vector<long long> A(N);
        for (int i = 0; i < N; ++i)
            A[i] = (i + 1LL) * nums[i];
        FenwickTree<long long> FT1(nums);
        FenwickTree<long long> FT2(A);
        vector<long long> result;
        result.reserve(Q);
        for (auto& q : queries) 
            if (q[0] == 1) 
            {
                int const& IDX = q[1];
                int const& VAL = q[2];
                long long delta = 1LL * VAL - nums[IDX];
                FT1.add(IDX, delta);
                FT2.add(IDX, (IDX + 1LL) * delta);
                nums[IDX] = VAL;
            }
            else 
            {
                int const& L = q[1], R = q[2];
                result.push_back(FT2.sum(L, R + 1) - 1LL * L * FT1.sum(L, R + 1));
            }
        return result;
    }
};
