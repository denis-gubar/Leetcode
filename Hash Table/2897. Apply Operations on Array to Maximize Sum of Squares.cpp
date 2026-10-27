static int const MOD = 1'000'000'007;
class Solution {
public:
    int maxSum(vector<int>& nums, int K) {
        array<int, 30> M{};
        for (unsigned int x : nums)
            while (x)
            {
                ++M[countr_zero(x)];
                x &= x - 1;
            }
        vector<pair<unsigned int, unsigned int>> P;
        P.reserve(30);
        for (int k = 29; k >= 0; --k)
            if (M[k])
                P.emplace_back(1 << k, M[k]);
        long long result = 0;
        for (int i = 0; i < K && !P.empty(); ++i)
        {
            long long x = 0;
            for (auto it = P.end(); it != P.begin();)
            {
                --it;
                x += it->first;
                if (--it->second == 0)
                    it = P.erase(it);
            }
            result += x * x % MOD;
        }
        return result % MOD;
    }
};
