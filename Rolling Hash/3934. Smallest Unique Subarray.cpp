class Solution {
public:
	template <int base = 100'003, int MOD = 1'000'000'007>
	struct HashString
	{
		HashString(vector<int> const& s) : data(s), N(s.size()), prefixes(vector<int>(N + 1)), power(prefixes)
		{
			power[0] = 1;
			for (int i = 1; i <= N; ++i)
			{
				power[i] = 1LL * power[i - 1] * base % MOD;
				prefixes[i] = (1LL * prefixes[i - 1] * base + s[i - 1]) % MOD;
			}
		}
		int hash(int start, int length) const
		{
			return (prefixes[start + length] - 1LL * prefixes[start] * power[length] % MOD + MOD) % MOD;
		}
		int N;
		vector<int> prefixes;
		vector<int> power;
		vector<int> data;
	};
	int smallestUniqueSubarray(vector<int>& nums) {
        int const N = nums.size();
		HashString<100'003, 1'000'000'007> H1(nums);
		HashString<110'009, 1'000'010'029> H2(nums);
		auto calc = [&](int length) -> bool
			{
				unordered_set<long long> U, D;
				for (int start = 0; start + length <= N; ++start)
				{
					int h1 = H1.hash(start, length);
					int h2 = H2.hash(start, length);
					long long key = (h1 << 30LL) | h2;
					if (D.find(key) != D.end())
						continue;
					if (auto it = U.find(key); it != U.end())
						U.erase(it), D.insert(key);
					else
						U.insert(key);
				}
				return !U.empty();
			};
		int a = 0, b = N;
		while (a + 1 < b)
		{
			int m = (a + b) / 2;
			if (calc(m))
				b = m;
			else
				a = m;
		}
        return b;
    }
};
