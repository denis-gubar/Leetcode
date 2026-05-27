static vector<bool> isPrime(10'001, 1);
bool static isInit = false;
static void init()
{
    if (!isInit)
    {
        isInit = true;
        isPrime[1] = isPrime[0] = 0;
        for (int i = 2; i * i < 10'001; ++i)
            if (isPrime[i])
                for (int k = i * i; k < 10'001; k += i)
                    isPrime[k] = 0;
    }
}
class Solution {
public:
    int sumOfPrimesInRange(int N) {
        init();
        int result = 0;
        int R = 0, x = N;
        while (x)
        {
            R = R * 10 + x % 10;
            x /= 10;
        }
        for (int i = min(N, R), e = max(N, R); i <= e; ++i)
            result += isPrime[i] * i;
        return result;
    }
};
