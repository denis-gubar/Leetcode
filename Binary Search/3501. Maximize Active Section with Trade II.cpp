static int A[50'002];
static int B[50'002];
static int F[50'002][17];
class Solution {
public:
    vector<int> maxActiveSectionsAfterTrade(string s, vector<vector<int>>& queries) {
        int const N = s.size(), Q = queries.size();
        int total = accumulate(s.begin(), s.end(), 0) - N * '0';
        int blockCount = 0;
        for (int i = 0; i < N; ++i)
            if (s[i] != '1')
            {
                int j = i;
                while (j + 1 < N && s[j + 1] == '0')
                    ++j;
                A[blockCount] = i;
                B[blockCount] = j;
                ++blockCount;
                i = j;
            }
        int const FN = blockCount - 1;
        for (int i = 0; i < FN; ++i)
            F[i][0] = (B[i] - A[i] + 1) + (B[i + 1] - A[i + 1] + 1);
        for (int j = 1; (1 << j) <= FN; ++j)
            for (int i = 0, end = FN - (1 << j); i <= end; ++i)
                F[i][j] = max(F[i][j - 1], F[i + (1 << (j - 1))][j - 1]);
        auto rmq = [](int L, int R)
            {
                int j = bit_width(static_cast<unsigned>(R - L + 1)) - 1;
                return max(F[L][j], F[R - (1 << j) + 1][j]);
            };
        auto clip = [](int i, int L, int R) -> int
            {
                return F[i][0] - max(0, L - A[i]) - max(0, B[i + 1] - R);
            };
        vector<int> result(Q, total);
        if (blockCount < 2)
            return result;
        for (int q = 0; q < Q; ++q)
        {
            int const& L = queries[q][0];
            int const& R = queries[q][1];
            int left = lower_bound(&B[0], &B[0] + blockCount, L) - &B[0];
            int right = upper_bound(&A[0], &A[0] + blockCount, R) - &A[0] - 2;
            if (left <= right)
                result[q] += max( {clip(left, L, R), clip(right, L, R), right - left < 2 ? 0 : rmq(left + 1, right - 1) });
        }
        return result;
    }
};
