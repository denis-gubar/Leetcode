class Solution {
public:
    long long countSubarrays(vector<int>& nums, int minK, int maxK) {
        long long result = 0;
        int const N = nums.size();
        auto isGood = [&](int x) -> bool
            {
                return x >= minK && x <= maxK;
            };
        for (int i = 0; i < N; ++i)
            if (isGood(nums[i]))
            {
                int j = i;
                while (j < N && isGood(nums[j]))
                    ++j;
                long long x = j - i + 1;
                result += x * (x - 1) / 2;
                i = j;
            }
        return result;
    }
};
