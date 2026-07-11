class Solution {
public:
	int maxIceCream(vector<int>& costs, int coins) {
		sort(costs.begin(), costs.end());
        int const N = costs.size();
		vector<long long> A;
        A.reserve(N);
		for (int i = 0; i < N; ++i)
		{
			if (!A.empty())
				A.push_back(A.back() + costs[i]);
			else
				A.push_back(costs[i]);
		}
		int result = lower_bound(A.begin(), A.end(), coins + 1) - A.begin();
		return result;
	}
};