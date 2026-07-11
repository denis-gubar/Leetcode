class Solution {
public:
    int maxValidPairSum(vector<int>& nums, int K) {
        int result = 0;
        int const N = nums.size();
        multiset<int> S;
        for (int i = 0; i < N; ++i)
        {
            if (i >= K)
                S.insert(nums[i - K]);
            if (!S.empty())
                result = max(result, nums[i] + *S.rbegin());
        }
        return result;
    }
};
