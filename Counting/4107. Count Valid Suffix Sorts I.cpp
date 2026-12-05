static int M[100'001];
class Solution {
public:
    int countSuffix(vector<int>& nums, vector<int>& target) {
        int const N = nums.size();
        memset(M, 0, sizeof(M));
        for (int i = 0; i < N; ++i) 
        {
            --M[nums[i]];
            ++M[target[i]];
        }
        for (int i = 1; i <= 100'000; ++i)
            if (M[i] != 0)
                return 0;
        int LCP = 0;
        while (LCP < N && nums[LCP] == target[LCP])
            ++LCP;
        int s = N - 1;
        for (int j = N - 2; j >= 0; --j) 
        {
            if (target[j] >= target[j + 1])
                s = j;
            else
                break;
        }
        return max(0, min(LCP, N - 1) - s + 1);
    }
};
