class Solution {
public:
    long long countPairs(vector<int>& nums, int D) {
        long long result = 0;
        unordered_map<int, vector<int>> M;
        int const N = nums.size();
        for (int i = 0; i < N; ++i)
        {            
            int x = nums[i];
            int sum = 0;
            while (x > 0)
            {
                sum += x % 10;
                x /= 10;
            }
            M[sum].push_back(i);
        }
        for (auto const& [key, V] : M)
        {
            for (int i = 0; i < V.size(); ++i)
            {
                auto it = lower_bound(V.begin() + i, V.end(), V[i] + D);
                if (it == V.end())
                    break;
                result += V.end() - it;
            }
        }
        return result;
    }
};
