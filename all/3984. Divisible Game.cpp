static int const MOD = 1'000'000'007;
static int F[1'000'001];
class Solution {
public:
    int maxSubArray(vector<int> const& nums, int K) {
        int const N = nums.size();
        long long result = -nums[0];
        int current = 0;
        long long a = 0;
        for (int i = 0; i < N; ++i)
        {
            if (nums[i] % K == 0)
                a += nums[i];
            else
                a -= nums[i];
            if (current < a)
                result = max(result, a - current);
            else
                current = a;
        }
        return result;
    }
    int divisibleGame(vector<int>& nums) {
        int const N = nums.size();
        set<int> S;
        S.insert(2);
        for (int a : nums)
        {
            int x = a;
            for (int d = 2; d * d <= x; ++d)
                if (x % d == 0)
                {
                    S.insert(d);
                    while (x % d == 0)
                        x /= d;
                }
            if (x > 1)
                S.insert(x);
        }
        long long best = -1;
        long long result = -2;
        for (int K : S)
        {
            long long current = maxSubArray(nums, K);
            if (current > best)
                best = current, result = best * K;
        }
        return (result + MOD) % MOD;
    }
};
