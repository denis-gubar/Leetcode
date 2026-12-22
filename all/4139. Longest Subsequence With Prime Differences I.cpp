bool static isInit = false;
static vector<bool> isPrime(101, 1);
static void init()
{
    if (!isInit)
    {
        isInit = true;
        isPrime[1] = isPrime[0] = 0;
        for (int i = 2; i * i < 101; ++i)
            if (isPrime[i])
                for (int k = i * i; k < 101; k += i)
                    isPrime[k] = 0;
    }
}
static int F[100];
class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums) {
        init();
        int const N = nums.size();
        fill_n(&F[0], N, 1);
        int result = 1;
        for (int i = 0; i < N; ++i)
        {
            for (int j = 0; j < i; ++j)
                if (isPrime[i - j])
                    F[i] = max(F[i], F[j] + 1);
            result = max(result, F[i]);
        }
        return result;
    }
};

