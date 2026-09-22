static long long F[100'001][5];
class Solution {
public:
    vector<long long> resultArray(vector<int>& nums, int K) {
        vector<long long> result(K);
        int const N = nums.size();
        if (K == 1)
        {
            return {1LL * N * (N + 1) / 2};
        }
        for (int j = 0; j < K; ++j)
            F[0][j] = 0;
        for (int i = 0; i < N; ++i)
        {
            memset(&F[i + 1][0], 0, sizeof(F[0]));
            int const x = nums[i] % K;
            ++F[i][1];
            for (int j = 0; j < K; ++j)
                F[i + 1][(x * j) % K] += F[i][j];
            for (int j = 0; j < K; ++j)
                result[j] += F[i + 1][j];
        }
        return result;
    }
};
