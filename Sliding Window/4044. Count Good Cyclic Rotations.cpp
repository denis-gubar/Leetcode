class Solution {
public:
    int countGoodRotations(vector<int>& nums) {
        int result = 0;
        int const N = nums.size();
        long long total = accumulate(nums.begin(), nums.end(), 0LL);
        long long current = accumulate(nums.begin(), nums.begin() + N / 2, 0LL);
        for (int i = 0; i < N; ++i)
        {
            if (current + current > total)
                ++result;
            current -= nums[i];
            current += nums[(i + N / 2) % N];
        }
        return result;
    }
};
