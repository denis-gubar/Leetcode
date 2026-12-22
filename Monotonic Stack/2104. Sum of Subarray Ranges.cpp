class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int const N = nums.size();
        long long minSum = 0, maxSum = 0;
        vector<int> S;
        S.reserve(N);
        for (int i = 0; i <= N; ++i)
        {
            while (!S.empty() && (i == N || nums[S.back()] > nums[i]))
            {
                int const j = S.back(); S.pop_back();
                int const left = S.empty() ? -1 : S.back();
                minSum += 1LL * nums[j] * (j - left) * (i - j);
            }
            S.push_back(i);
        }
        S.clear();
        for (int i = 0; i <= N; ++i)
        {
            while (!S.empty() && (i == N || nums[S.back()] < nums[i]))
            {
                int const j = S.back(); S.pop_back();
                int const left = S.empty() ? -1 : S.back();
                maxSum += 1LL * nums[j] * (j - left) * (i - j);
            }
            S.push_back(i);
        }
        return maxSum - minSum;
    }
};
