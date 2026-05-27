class Solution {
public:
    int maxFixedPoints(vector<int>& nums) {
        int const N = nums.size();
		vector<int> M;
		M.reserve(N);
		vector<pair<int, int>> P;
		P.reserve(N);
		for (int i = 0; i < N; ++i)
		{
			int const& x = nums[i];
			if (nums[i] <= i)
				P.emplace_back(i - nums[i], nums[i]);
		}
		sort(P.begin(), P.end());
		for (pair<int, int> p: P)
		{
			auto it = lower_bound(M.begin(), M.end(), p.second);
			if (it == M.end())
				M.push_back(p.second);
			else
				*it = p.second;
		}
        return M.size();
    }
};
