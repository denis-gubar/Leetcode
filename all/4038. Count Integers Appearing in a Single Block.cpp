class Solution {
public:
    int countSpecialIntegers(vector<int>& nums) {
        int result = 0;
        int const N = nums.size();
        unordered_map<int, int> M, L, R;
        for (int i = 0; i < N; ++i)
        {
            int const& x = nums[i];
            if (++M[x] == 1)
                L[x] = i;
            R[x] = i;
        }
        for (auto [x, count] : M)
            if (R[x] - L[x] + 1 == count)
                ++result;
        return result;
    }
};
