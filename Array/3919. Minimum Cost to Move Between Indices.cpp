static long long A[100'001];
static long long B[100'001];
class Solution {
public:
    vector<int> minCost(vector<int>& nums, vector<vector<int>>& queries) {
        int const N = nums.size(), Q = queries.size();
        vector<int> result(Q);
        memset(A, 0, sizeof(A));
        memset(B, 0, sizeof(B));
        for (int i = 0; i < N - 1; ++i)
            if (i == 0 || nums[i + 1] - nums[i] < nums[i] - nums[i - 1])
                A[i + 1] = A[i] + 1;
            else
                A[i + 1] = A[i] + nums[i + 1] - nums[i];
        for (int i = N - 1; i > 0; --i)
            if (i == N - 1 || nums[i + 1] - nums[i] >= nums[i] - nums[i - 1])
                B[i] = B[i + 1] + 1;
            else
                B[i] = B[i + 1] + nums[i] - nums[i - 1];
        for (int q = 0; q < Q; ++q)
        {
            int const& L = queries[q][0];
            int const& R = queries[q][1];
            if (L == R)
                continue;
            if (L < R)
                result[q] = A[R] - A[L];
            else
                result[q] = B[R + 1] - B[L + 1];
        }
        return result;
    }
};
