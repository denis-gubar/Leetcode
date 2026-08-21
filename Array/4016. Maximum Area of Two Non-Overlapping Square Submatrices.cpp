static int F[501][501];
static int R[501];
static int C[501];
static int F1[502][11];
static int F2[502][11];
class Solution {
public:
    int maxArea(vector<vector<int>>& matrix) {
        int result = 0;
        int N = matrix.size(), M = matrix[0].size();
        memset(F, 0, sizeof(F));
        memset(R, 0, sizeof(R));
        memset(C, 0, sizeof(C));
        for (int i = N - 1; i >= 0; --i)
            for (int j = M - 1; j >= 0; --j)
                if (matrix[i][j])
                {
                    F[i][j] = 1 + min({ F[i + 1][j], F[i][j + 1], F[i + 1][j + 1] });
                    R[i] = max(R[i], F[i][j]);
                    C[j] = max(C[j], F[i][j]);
                }
        for (int i = 0; i < N; ++i)
            F1[i][0] = R[i];
        for (int j = 1; (1 << j) <= N; ++j)
            for (int i = 0, end = N - (1 << j); i <= end; ++i)
                F1[i][j] = max(F1[i][j - 1], F1[i + (1 << (j - 1))][j - 1]);
        auto rmqR = [](int L, int R)
            {
                if (L > R)
                    return 0;
                if (L == R)
                    return F1[L][0];
                int j = 0;
                while (L + (1 << (j + 1)) <= R)
                    ++j;
                return max(F1[L][j], F1[R - (1 << j) + 1][j]);
            };
        for (int i = 0; i < M; ++i)
            F2[i][0] = C[i];
        for (int j = 1; (1 << j) <= M; ++j)
            for (int i = 0, end = M - (1 << j); i <= end; ++i)
                F2[i][j] = max(F2[i][j - 1], F2[i + (1 << (j - 1))][j - 1]);
        auto rmqC = [](int L, int R)
            {
                if (L > R)
                    return 0;
                if (L == R)
                    return F2[L][0];
                int j = 0;
                while (L + (1 << (j + 1)) <= R)
                    ++j;
                return max(F2[L][j], F2[R - (1 << j) + 1][j]);
            };
        for (int i = N - 1; i >= 0; --i)
            for (int j = M - 1; j >= 0; --j)
                if (int const& X = F[i][j]; X > 0)
                    result = max({ result, min(rmqR(0, i - X), X), min(rmqC(0, j - X), X) });
        return result * result;
    }
};
