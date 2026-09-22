static short F[5'002];
class Solution {
public:
    int minOperations(vector<int>& nums, int sum) {
        int result = 0;
        int const N = nums.size();
        memset(F, 100, sizeof(F));
        short const INF = F[0];
        auto update = [](short& x, short value)
            {
                if (x > value)
                    x = value;
            };
        F[0] = 0;
        short HWM = 0;
        short const s1 = sum + 1;
        vector<pair<short, short>> X;
        X.reserve(100);
        unordered_set<short> S;
        for (short a : nums)
        {
            X.clear();
            S.clear();
            short nHWM = HWM;
            short x = a;
            short count = 0;
            while (x > 0)
            {
                if (x <= sum)
                {
                    nHWM = max<short>(nHWM, HWM + x);
                    X.push_back({ x, count });
                    short z = x, delta = 0;
                    while (z <= sum && S.insert(z).second)
                    {
                        nHWM = max<short>(nHWM, HWM + z);
                        X.push_back({ z, count + delta });
                        z *= 2;
                        ++delta;
                    }
                }
                x /= 2;
                ++count;
            }            
            for (short i = min<short>(sum - 1, HWM); i >= 0; --i)
                for (auto [x, count] : X)
                    update(F[min<short>(s1, i + x)], F[i] + count);
            HWM = nHWM;
        }
        if (F[sum] == INF)
            return -1;
        return F[sum];
    }
};
