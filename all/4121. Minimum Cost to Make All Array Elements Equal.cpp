class Solution {
public:
    long long minCost(vector<int>& nums) {
        int const N = nums.size();
        long long result = 1LL << 50;
        int L = 0;
        while (L < N) 
        {
            int R = L;
            while (R + 1 < N && nums[R + 1] == nums[L])
                ++R;
            if (L == 0 && R == N - 1)
                return 0;
            long long const& x = nums[L];
            long long cost = 0;
            bool flag = true;
            if (L > 0) 
            {
                if (L < N - 1)
                    cost += 1LL * L * x;
                else
                    flag = false;
            }
            if (R < N - 1) 
            {
                if (R > 0)
                    cost += 1LL * (N - R - 1) * x;
                else
                    flag = false;
            }
            if (flag)
                result = min(result, cost);
            L = R + 1;
        }
        return result;
    }
};
