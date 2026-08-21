class Solution {
public:
    long long maxPairStrength(vector<int>& nums) {
        long long result = 0;
        int const N = nums.size();
        for (int i = 0; i < N; ++i)
            for (int j = i + 1; j < N; ++j)
                result = max(result, 1LL * nums[i] * nums[j] / gcd(nums[i], nums[j]) / gcd(nums[i], nums[j]));
        return result;
    }
};
