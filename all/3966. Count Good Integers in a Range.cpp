//digit count, prev digit, isB, isZero
static long long F[17][10][2][2];
class Solution {
public:
    long long calc(long long X, int K)
    {
        string B = to_string(X);
        int const N = B.size();
        memset(F, 0, sizeof(F));
        F[0][0][true][true] = 1;
        for (int i = 0; i < N; ++i)
            for (int prevDigit = 0, b = B[i] - '0'; prevDigit < 10; ++prevDigit)
                for (int digit = 0; digit < 10; ++digit)
                    for (int isB = 0; isB < 2; ++isB)
                        if (!isB || digit <= b)
                            for (int isZero = 0; isZero < 2; ++isZero)
                                if (isZero || abs(digit - prevDigit) <= K)
                                    F[i + 1][digit][isB && digit == b][isZero && digit == 0] += F[i][prevDigit][isB][isZero];
        long long result = 0;
        for (int prevDigit = 0; prevDigit < 10; ++prevDigit)
            result += F[N][prevDigit][false][false] + F[N][prevDigit][true][false];
        return result;
    }
    long long goodIntegers(long long L, long long R, int K) {
        return calc(R, K) - calc(L - 1, K);
    }
};
