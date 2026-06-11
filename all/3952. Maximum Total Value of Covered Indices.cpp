static long long F[100'001][2];
class Solution {
public:
    long long maxTotal(vector<int>& nums, string s) {
        int const N = nums.size();
        s.push_back('0');
        memset(F, -1, sizeof(F));
        F[0][0] = 0;
        auto update = [](long long& x, long long value)
            {
                if (x < value)
                    x = value;
            };
        for (int i = 0; i < N; ++i)
        {
            if (F[i][0] >= 0)
            {
                update(F[i + 1][0], F[i][0] + (s[i] == '0' ? 0 : nums[i]));
                if (s[i + 1] == '1')
                    update(F[i + 1][1], F[i][0] + nums[i]);
            }
            if (F[i][1] >= 0)
            {
                update(F[i + 1][0], F[i][1]);
                if (s[i + 1] == '1')
                    update(F[i + 1][1], F[i][1] + nums[i]); 
            }
        }        
        return max(F[N][0], F[N][1]);
    }
};
