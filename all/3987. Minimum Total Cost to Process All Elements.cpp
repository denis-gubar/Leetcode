static int const MOD = 1'000'000'007;
class Solution {
public:
    int minimumCost(vector<int>& nums, int K) {
        int const N = nums.size();
        long long result = 0;
        long long sum = K;
        for (long long x : nums)
        {
            if (x > sum)
            {
                long long delta = (x - sum + K - 1) / K;
                result += delta;
                sum += delta * K;
            }
            sum -= x;
        }
        result %= MOD;
        result = result * (result + 1) / 2;
        return result % MOD;
    }
};
