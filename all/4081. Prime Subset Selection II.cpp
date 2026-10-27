static vector<bool> isPrime(1'001, 1);
static int primes[168];
static int primeCount = 0;
static bool isInit = false;
static void init()
{
    if (!isInit)
    {
        isInit = true;
        memset(primes, 0, sizeof(primes));
        for (int i = 2; i * i < 1'001; ++i)
            if (isPrime[i])
                for (int k = i * i; k < 1'001; k += i)
                    isPrime[k] = 0;
        for (int i = 2; i < 1'001; ++i)
            if (isPrime[i])
            {
                primes[primeCount] = i;
                ++primeCount;
            }
    }
}
class Solution {
public:
    vector<int> maxPrimeSubset(int N, int S) {
        init();
        vector<vector<int>> F(S + 1);
        vector<bool> isValid(S + 1, false);
        isValid[0] = true; 
        for (int pi = 0; pi < primeCount; ++pi)
        {
            int const& p = primes[pi];
            if (p > N)
                break;
            for (int j = S; j >= p; --j) 
            {
                if (!isValid[j - p])
                    continue;
                vector<int> A = F[j - p];
                A.push_back(p);
                if (!isValid[j])
                {
                    isValid[j] = true;
                    F[j] = move(A);
                } 
                else if (A.size() < F[j].size() || A.size() == F[j].size() && A < F[j]) 
                    F[j] = move(A);
            }
        }
        for (int j = S; j >= 1; --j)
            if (isValid[j])
                return F[j];
        return { };
    }
};
