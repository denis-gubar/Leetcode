class Solution {
public:
    int countKthRoots(int L, int R, int K) {
        int result = 0;
        if (K == 1)
            return R - L + 1;
        for (int i = 0; ; ++i)
        {
            long long x = 1;
            for (int k = 0; k < K; ++k)
                x *= i;
            if (x > R)
                break;
            result += x >= L;
        }
        return result;
    }
};
