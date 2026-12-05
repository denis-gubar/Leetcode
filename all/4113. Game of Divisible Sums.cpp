static long long F[100'001][2];
class Solution {
public:
    long long maxDifference(vector<int>& nums) {
        int const N = nums.size();
        memset(F, 0, sizeof(F));
        for (int i = N - 1; i >= 0; --i) 
        {
            long long& best = F[i][0];
            best = LLONG_MIN;
            long long x = nums[i];
            long long delta = (x % 3 == 0) ? F[i + 1][1] : F[i + 1][0];
            best = max(best, x + delta);
            if (i + 1 < N) 
            {
                x = nums[i] + nums[i + 1];
                delta = (x % 3 == 0) ? F[i + 2][1] : F[i + 2][0];
                best = max(best, x + delta);
            }
            long long& worst = F[i][1];
            worst = LLONG_MAX;
            x = nums[i];
            delta = (x % 3 == 0) ? F[i + 1][0] : F[i + 1][1];
            worst = min(worst, -x + delta);
            if (i + 1 < N) 
            {
                x = nums[i] + nums[i + 1];
                delta = (x % 3 == 0) ? F[i + 2][0] : F[i + 2][1];
                worst = min(worst, -x + delta);
            }
            F[i][1] = worst;
        }
        return F[0][0];
    }
};
