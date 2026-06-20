static int F[1'000][1'000];
static int const MOD = 1'000'000'007;
static short int LEFT[1'000][4];
static short int RIGHT[1'000][4];
class Solution {
public:
    int countPalindromicSubsequences(string s) {
        int const N = s.size();
        memset(F, 0, sizeof(F));
        LEFT[0][0] = LEFT[0][1] = LEFT[0][2] = LEFT[0][3] = -1;
        LEFT[0][s[0] - 'a'] = 0;
        for (int i = 1; i < N; ++i)
        {
            memcpy(&LEFT[i], &LEFT[i - 1], sizeof(LEFT[i]));
            LEFT[i][s[i] - 'a'] = i;
        }
        RIGHT[N - 1][0] = RIGHT[N - 1][1] = RIGHT[N - 1][2] = RIGHT[N - 1][3] = N;
        RIGHT[N - 1][s[N - 1] - 'a'] = N - 1;
        for (int i = N - 2; i >= 0; --i)
        {
            memcpy(&RIGHT[i], &RIGHT[i + 1], sizeof(RIGHT[i]));
            RIGHT[i][s[i] - 'a'] = i;
        }
        for (int i = 0; i < N; ++i)
            F[i][i] = 1;
        for(int length = 2; length <= N; ++length)
            for (int i = 0, j = i + length - 1; j < N; ++i, ++j)
            {
                int c = s[i] - 'a';
                if (s[i] != s[j])
                {
                    F[i][j] = (0LL + MOD + F[i + 1][j] + F[i][j - 1] - F[i + 1][j - 1]) % MOD;
                    continue;
                }
                F[i][j] = (MOD + 2LL * F[i + 1][j - 1] + 2 * (RIGHT[i + 1][c] == j) + (RIGHT[i + 1][c] == LEFT[j - 1][c]) -
                    (RIGHT[i + 1][c] < LEFT[j - 1][c] ? F[RIGHT[i + 1][c] + 1][LEFT[j - 1][c] - 1] : 0)) % MOD;
            }
        return F[0][N - 1];
    }
};
