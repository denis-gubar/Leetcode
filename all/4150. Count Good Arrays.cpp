static int const MOD = 1'000'000'007;
class Solution {
public:
    int countGoodArrays(vector<int>& nums) {
        int const N = nums.size();
        long long result = 0;
        vector<long long> F(101), NF(101);
        for (int x = 1; x <= nums[0]; ++x)
            F[x] = 1;
        for (int i = 1; i < N; ++i)
        {
            fill(NF.begin(), NF.end(), 0);
            for (int x = 1; x <= nums[i]; ++x)
            {
                long long sum = F[x];
                if (x > 1)
                    sum += F[x - 1];
                if (x < 100)
                    sum += F[x + 1];
                NF[x] = sum % MOD;
            }
            F.swap(NF);
        }
        for (int x = 1; x <= 100; ++x)
            result += F[x];
        return result % MOD;
    }
};
