class Solution {
public:
    int minOperations(vector<int>& nums, int K) {
        int const N = nums.size();
        if (N < 2)
            return 0;
        int result = 1 << 30;
        for(int x = 0; x < K; ++x)
            for (int y = 0; y < K; ++y)
            {
                if (x != y)
                {
                    int current = 0;
                    for (int i = 0; i < N; i += 2)
                    {
                        int a = (K - x + nums[i]) % K;
                        int b = K - a;
                        current += min(a, b);
                    }
                    for (int i = 1; i < N; i += 2)
                    {
                        int a = (K - y + nums[i]) % K;
                        int b = K - a;
                        current += min(a, b);
                    }
                    result = min(result, current);
                }
            }
        return result;
    }
};
