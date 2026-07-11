static long long A[200'010];
class Solution {
public:
    long long getSum(vector<int>& nums) {
		long long result = 0;
		int const X = nums.size();
		vector<int> P;
		P.reserve(X * 2 + 5);
		P.push_back(-1);
		for (int x : nums)
			P.push_back(0), P.push_back(x);
		P.push_back(0);
		P.push_back(-2);		
		int const N = P.size();
		vector<int> LPS(N);
		LPS[2] = 1;
		int C = 2, R = 3;
		for (int i = 3; i < N - 2; ++i)
		{
			int iMirror = 2 * C - i;
			int diff = R - i;
			if (diff > 0)
				LPS[i] = min(LPS[iMirror], diff);
			while (P[i - LPS[i] - 1] == P[i + LPS[i] + 1])
				++LPS[i];
			if (i + LPS[i] > R)
				R = i + LPS[i], C = i;
		}
		A[0] = 0;
		for (int i = 0; i < X; ++i)
			A[i + 1] = A[i] + nums[i];
		for (int i = 2; i < N - 2; ++i)
		{
			int const L = (i - LPS[i]) / 2;
			int const R = L + LPS[i];
			result = max(result, A[R] - A[L]);
		}
		//return result;
		return result;
    }
};
