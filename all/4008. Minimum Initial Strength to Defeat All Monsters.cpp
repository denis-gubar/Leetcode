static long long B[50'001];
class Solution {
public:
    long long minInitialStrength(vector<int>& monsters, vector<vector<int>>& boosts) {
        long long total = accumulate(monsters.begin(), monsters.end(), 0LL);
        int const N = monsters.size(), NB = boosts.size();
        memset(B, 0, sizeof(B));
        for (int i = 0; i < NB; ++i)
        {
            int const& L = boosts[i][0];
            int const& R = boosts[i][1];
            int const& V = boosts[i][2];
            B[L] += V;
            B[R + 1] -= V;
        }
        long long a = -1, b = total;
        auto calc = [N, &monsters](long long m) -> bool
            {
                long long balance = 0;
                long long current = m;
                for (int i = 0; i < N; ++i)
                {
                    balance += B[i];
                    if (current + balance < monsters[i])
                        return false;
                    current = max(0LL, current - monsters[i]);
                }
                return true;
            };
        while (a + 1 < b)
        {
            long long m = (a + b) / 2;
            if (calc(m))
                b = m;
            else
                a = m;
        }
        return b;
    }
};
