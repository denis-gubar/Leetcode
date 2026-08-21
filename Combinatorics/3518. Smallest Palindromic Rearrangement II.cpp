static short M[128];
static multiset<int> S;
class Solution {
public:
	int nextPermutation(string& nums, int pos) {
		int const N = nums.size();
		if (N < 2) return -1;
		while (pos >= 0 && nums[pos] >= nums[pos + 1])
			--pos;
		if (pos >= 0)
		{
			int bestPos = N - 1;
			while (bestPos >= 0 && nums[bestPos] <= nums[pos])
				--bestPos;
			swap(nums[pos], nums[bestPos]);
		}
		reverse(nums.begin() + pos + 1, nums.end());
		return pos;
	}
	int countPermutations(int N, int K)
	{
		int const MAX_K = K + 1;
		if (S.size() < 2)
			return 1;
		if (S.size() == 2 && *S.begin() == 1)
			return N;
		if (S.size() == 3 && *S.begin() == 1 && *next(S.begin()) == 1)
			return min(MAX_K, N * (N - 1));
		if (S.size() >= 10 || *prev(S.end()) > 10 && *prev(prev(S.end())) > 10 || *prev(S.end()) > 150 && *prev(prev(S.end())) > 2)
			return MAX_K;
		list<int> L;
		for (char c = 'a'; c <= 'z'; ++c)
		{
			if (M[c] == 0)
				continue;
			for (int i = 2; i <= M[c]; ++i)
				L.push_back(i);
		}
		long long result = 1;
		for (int i = 1; i <= N; ++i)
		{
			result *= i;
			for (auto it = L.begin(); it != L.end(); )
			{
				if (result % *it == 0)
					result /= *it, it = L.erase(it);
				else
					++it;
			}
			if (result > 1'000'000'000)
				return MAX_K;
		}
		return result;
	}
	string getKthPermutation(string const& s, int K)
	{
		int const N = s.size();
		if (N == 1 && K > 0)
			return {};
		string result;
		result.reserve(N);
		for (int i = 0; i < N; ++i)
		{
			int const rest = N - 1 - i;
			if (K == 0)
			{
				for (char c = 'a'; c <= 'z'; ++c)
					while (M[c] > 0)
					{
						result.push_back(c);
						--M[c];
					}
				S.clear();
				break;
			}
			for (char c = 'a'; c <= 'z'; ++c)
			{
				if (M[c] == 0)
					continue;
				if (--M[c] == 0)
					S.erase(S.find(1));
				else
					S.erase(S.find(M[c] + 1)), S.insert(M[c]);
				if (int count = countPermutations(rest, K); K < count)
				{
					result += c;
					break;
				}
				else
				{
					K -= count;
					if (++M[c] == 1)
						S.insert(1);
					else
						S.erase(S.find(M[c] - 1)), S.insert(M[c]);
				}
			}
		}
		return result;
	}
	string smallestPalindrome(string s, int K) {
		int const N = s.size(), N2 = N / 2;
		S.clear();
		if (N == 1 && K == 1)
			return s;
		string t(s.begin(), s.begin() + N2);
		string result;
		result.reserve(N);
		sort(t.begin(), t.end());
		int total = 1;
		memset(M, 0, sizeof(M));
		for (char c : t)
			++M[c];
		for (char c = 'a'; c <= 'z'; ++c)
		{
			if (M[c] == 0)
				continue;
			S.insert(M[c]);
		}
		if (countPermutations(N2, K) < K)
			return {};
		t = getKthPermutation(t, K - 1);
		if (t.empty())
			return {};
		for (char c : t)
			result += c;
		if (N % 2 == 1)
			result += s[N / 2];
		for (int i = N / 2 - 1; i >= 0; --i)
			result += t[i];
		return result;
	}
};