static int const MOD = 1'000'000'007;
class Solution {
public:
	int power(int x, int n)
	{
		if (n == 0)
			return 1;
		if (n == 1)
			return x;
		long long result = x;
		long long extra = 1;
		while (n > 1)
		{
			if (n % 2)
			{
				extra *= result;
				extra %= MOD;
			}
			result *= result;
			result %= MOD;
			n /= 2;
		}
		return result * extra % MOD;
	}
	int div(int x)
	{
		return power(x, MOD - 2);
	}
	int C(int N, int K)
	{
		if (K < 0 || K > N)
			return 0;
		if (K == 0 || K == N)
			return 1;
		if (K > N - K)
			K = N - K;
		int P = 1, Q = 1;
		for (int i = 0; i < K; ++i)
		{
			P = 1LL * P * (N - i) % MOD;
			Q = 1LL * Q * (i + 1) % MOD;
		}
		return 1LL * P * div(Q) % MOD;
	}
    int countValidSequences(int N, int K) {
        if (K >= N)
            return 0;
		int total = C(N - 1, K - 1);
		int odd = 0;
		if ((N - K) % 2 == 0)
		{
			int rest = (N - K) / 2;
			odd = C(rest + K - 1, K - 1);
		}
        return (total - odd + MOD) % MOD;
    }
};
