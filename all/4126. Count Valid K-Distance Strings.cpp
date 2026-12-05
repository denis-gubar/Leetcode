class Solution {
public:
	int const MOD = 1'000'000'007;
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
	int countValidStrings(int n, int k) {
		if (k == 0)
			return 0;
		if (k >= n)
			return power(26, n);
		return 1LL * power(26, k) * power(25, n - k) % MOD;
	}
};
