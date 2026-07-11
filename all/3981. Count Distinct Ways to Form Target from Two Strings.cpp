static int const MOD = 1'000'000'007;
static int A1[26][101];
static int A2[26][101];
static int F[101][101][101][4];
class Solution {
public:
    int interleaveCharacters(string word1, string word2, string target) {
        long long result = 0;
        int const W1 = word1.size(), W2 = word2.size(), N = target.size();
        memset(F, 0, sizeof(F));
        F[0][0][0][0] = 1;
        for (int c = 0; c < 26; ++c)
            A1[c][W1] = W1, A2[c][W2] = W2;
        for (int i = W1 - 1; i >= 0; --i)
        {
            for (int c = 0; c < 26; ++c)
                A1[c][i] = A1[c][i + 1];
            A1[word1[i] - 'a'][i] = i;
        }
        for (int j = W2 - 1; j >= 0; --j)
        {
            for (int c = 0; c < 26; ++c)
                A2[c][j] = A2[c][j + 1];
            A2[word2[j] - 'a'][j] = j;
        }
        auto add = [](int& x, int value)
            {
                x += value;
                if (x >= MOD)
                    x -= MOD;
            };
        for(int i = 0; i <= W1; ++i)
            for (int j = 0; j <= W2; ++j)
            {
                for (int k = 0; k < N; ++k)
                    for (int mask = 0; mask < 4; ++mask)
                        if (F[i][j][k][mask] > 0)
                        {
                            for(int ni = i; ni < W1; ++ni)
                                if (target[k] == word1[ni])
                                    add(F[ni + 1][j][k + 1][mask | 1], F[i][j][k][mask]);
                            for (int nj = j; nj < W2; ++nj)
                                if (target[k] == word2[nj])
                                    add(F[i][nj + 1][k + 1][mask | 2], F[i][j][k][mask]);
                        }
            }
        for (int i = 0; i <= W1; ++i)
            for (int j = 0; j <= W2; ++j)
                result += F[i][j][N][3];
        return result % MOD;
    }
};
