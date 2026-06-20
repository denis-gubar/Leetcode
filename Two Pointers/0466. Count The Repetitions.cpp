static uint8_t F[101][26];
static int A[100];
static int B[100];
class Solution {
public:
    int getMaxRepetitions(string s1, int n1, string s2, int n2) {
        int const N = s1.size(), N2 = s2.size();
        fill(&F[N][0], &F[N][0] + 26, N);
        for (int i = N - 1; i >= 0; --i)
        {
            for (uint8_t c = 0; c < 26; ++c)
                F[i][c] = F[i + 1][c];
            F[i][s1[i] - 'a'] = i;
        }
        for (uint8_t c = 0; c < 26; ++c)
            if (F[0][c] < N)
                for (int i = N - 1; F[i][c] == N; --i)
                    F[i][c] = F[0][c] + N;
        for (char c : s2)
            if (F[0][c - 'a'] == N)
                return 0;
        int count = 1;
        uint8_t pos = 0;
        for (char c : s2)
        {
            pos = F[pos][c - 'a'];
            if (pos >= N)
                ++count, pos -= N;
            if (++pos == N)
                ++count, pos = 0;
        }
        if (count - (pos == 0) > n1)
            return 0;
        int k = 1;
        if (count - (pos == 0) == n1)
            return k / n2;
        memset(A, 0, sizeof(A));
        while (A[pos] == 0)
        {
            A[pos] = count - (pos == 0);
            B[pos] = k;
            for (int i = 0; i < N2; ++i)
            {
                char const& c = s2[i];
                pos = F[pos][c - 'a'] + 1;
                if (pos >= N)
                {
                    pos -= N;
                    if (++count > n1)
                        return (k - (i + 1 == N2)) / n2;
                }
            }
            ++k;
        }
        int delta = k - B[pos];
        int period = count - (pos == 0) - A[pos];
        int x = (n1 - (count - (pos == 0))) / period;
        count += x * period;
        k += x * delta;
        if (count > n1)
            return k / n2;
        while (true)
        {         
            if (count > n1)
                return k / n2;
            for (int i = 0; i < N2; ++i)
            {
                char const& c = s2[i];
                pos = F[pos][c - 'a'] + 1;
                if (pos >= N)
                {
                    pos -= N;
                    if (++count > n1)
                        return (k + (pos == 0 && i + 1 == N2)) / n2;
                }
            }
            ++k;
        }
        return -1;
    }
};
