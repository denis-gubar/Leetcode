class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int K) {
        int const N = nums.size();
        vector<long long> preNums(N + 1, 0), preCost(N + 1, 0);
        for (int i = 0; i < N; ++i)
            preNums[i + 1] = preNums[i] + nums[i], preCost[i + 1] = preCost[i] + cost[i];
        long long const totalCost = preCost[N];
        vector<long long> F(N + 1, 1LL << 50);
        F[N] = 0;
        for (int i = N - 1; i >= 0; --i)
            for (int j = i; j < N; ++j)
            {
                long long const first = (preNums[j + 1] + K) * (preCost[j + 1] - preCost[i]);
                long long const shift = K * (totalCost - preCost[j + 1]);
                long long const current = first + F[j + 1] + shift;
                if (current < F[i]) 
                    F[i] = current;
            }
        return F[0];
    }
};
