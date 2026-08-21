static int A[100'002];
class Solution {
public:
    int maximumGap(string skill, string station) {
        int result = 0;
        int const N = skill.size(), M = station.size();
        if (N == 1)
            return 0;
        A[M + 1] = A[M] = 0;
        vector<int> S;
        S.reserve(N);
        for (int i = M - 1, j = N - 1; i >= 0; --i)
        {
            if (j < 0)
            {
                A[i] = A[i + 1];
                continue;
            }
            if (station[i] == skill[j])
                A[i] = A[i + 1] + 1, --j, S.push_back(i);
            else
                A[i] = A[i + 1];
        }
        for (int i = 1; i < N; ++i)
            result = max(result, S[i - 1] - S[i]);
        for (int i = -1, j = 0; j < N; ++j)
        {
            while (skill[j] != station[i + 1])
                ++i;
            ++i;
            if (N - j < 2)
                continue;
            int rest = S[N - j - 2];
            result = max(result, rest - i);
        }
        return result;
    }
};
