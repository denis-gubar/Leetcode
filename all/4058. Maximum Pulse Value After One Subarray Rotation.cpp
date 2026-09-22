class Solution {
public:
    long long maxValue(vector<int>& nums) {
        int N = nums.size();
        long long result = 0;
        for (int i = 0; i < N; ++i)
            result += (2 * (i % 2 == 0) - 1) * nums[i];
        if (N < 2)
            return result;
        long long max_odd = -2 * nums[0];
        long long const INF = -(1LL << 40);
        long long max_even = INF;
        long long max_delta = INF;
        for (int i = 1; i < N; ++i) 
        {
            long long const x = -2 * ((2 * (i % 2 == 0) - 1) * nums[i]);
            long long next_even = max_odd + x;
            long long next_odd = max(x, max_even + x);
            max_even = next_even;
            max_odd = next_odd;
            max_delta = max(max_delta, max_even);
        }
        return result + max(0LL, max_delta);
    }
};
