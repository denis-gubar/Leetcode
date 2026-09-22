class Solution {
public:
    long long countIntersectingIntervals(vector<vector<int>>& intervals) {
        int const N = intervals.size();
        vector<int> A(N), B(N);
        for (int i = 0; i < N; ++i)
            A[i] = intervals[i][0], B[i] = intervals[i][1];
        sort(A.begin(), A.end());
        sort(B.begin(), B.end());
        long long result = 1LL * N * (N - 1) / 2;
        int pos = 0;
        for (int i = 0; i < N; ++i)
        {
            while (pos < N && A[pos] <= B[i])
                ++pos;
            result -= N - pos;
        }
        return result;
    }
};
