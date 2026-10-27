class Solution {
public:
    int resilientSubarray(vector<int>& nums, int K) {
        int const N = nums.size();
        int result = 1;
        for (int i = 0; i < N; ) 
        {
            int const r = nums[i] % K;
            int j = i;
            while (j < N && nums[j] % K == r) 
                ++j;
            int const length = j - i;
            int const period = K / gcd(r, K);
            int const max_m = 1 + ((length - 1) / period) * period;
            result = max(result, max_m);
            i = j;
        }
        return result;
    }
};
