static int const MOD = 1'000'000'007;
class Solution {
public:
	int power(int x, long long n)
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
    int sumDecoded(vector<long long>& nums) {
        long long result = 0;
        int const N = nums.size();
        for (long long z : nums)
        {
            long long width = z % 10;
            long long d = z / 10;
			string s = to_string(d);
			long long x = stoll(s.substr(0, width)) % MOD;
			long long y = stoll(s.substr(width));
			result += power(x, y);
        }
        return result % MOD;
    }
};
