static vector<bool> isPrime(160'001, 1);
static int primes[15'000];
static bool isInit = false;
static void init()
{
    if (!isInit)
    {
        isInit = true;
        memset(primes, 0, sizeof(primes));
        for (int i = 2; i * i < 160'000; ++i)
            if (isPrime[i])
                for (int k = i * i; k < 160'000; k += i)
                    isPrime[k] = 0;
        int primeCount = 0;
        int sum = 0;
        for (int i = 2; sum < 1'000'000'000; ++i)
            if (isPrime[i])
            {
                primes[primeCount] = i;               
                sum += i;
                ++primeCount;
            }
    }
}
class Solution {
public:
    vector<int> maxPrimes(int N, int S) {
        init();
        vector<int> result;
        result.reserve(15'000);
        int sum = 0;
        int primeCount = 0;
        while (true)
        {
            int x = primes[primeCount];
            if (x > N)
                break;
            ++primeCount;
            if (sum + x > S)
                break;
            sum += x;
            result.push_back(x);
        }
        return result;
    }
};
