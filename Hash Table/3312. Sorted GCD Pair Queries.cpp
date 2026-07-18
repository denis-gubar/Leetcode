static int M[50'001];
static long long G[50'001];
static long long A[50'002];
class Solution {
public:
    vector<int> gcdValues(vector<int>& nums, vector<long long>& queries) {
        int const Q = queries.size();        
        int const MAX_V = *max_element(nums.begin(), nums.end());
        fill(&M[0], &M[0] + MAX_V + 1, 0);
        fill(&G[0], &G[0] + MAX_V + 1, 0);
        for (int x : nums)
            ++M[x];
        for (int i = MAX_V; i > 0; --i)
        {
            for (int j = i; j <= MAX_V; j += i)
                G[i] += M[j];
            G[i] = (G[i] - 1) * G[i] / 2;
            for (int j = 2 * i; j <= MAX_V; j += i)
                G[i] -= G[j];
        }
        A[0] = 0;
        for (int i = 0; i <= MAX_V; ++i)
            A[i + 1] = A[i] + G[i];
        vector<int> result(Q);
        for (int q = 0; q < Q; ++q)
            result[q] = lower_bound(&A[0], &A[0] + MAX_V + 1, queries[q] + 1) - &A[0] - 1;
        return result;
    }
};
