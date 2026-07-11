class Solution {
public:
    long long maxSum(vector<int>& nums, int K, int MULT) {
        long long result = 0;
        sort(nums.begin(), nums.end(), greater{});
        for (int i = 0; i < K; ++i)
        {
            long long x = nums[i];
            result += max(x, x * MULT);
            --MULT;
        }
        return result;
    }
};
