static int F[300'001];
class Solution {
public:
    vector<int> validSequence(string word1, string word2) {
        int const N1 = word1.size(), N2 = word2.size();
        memset(F, 0, sizeof(F));
        for (int i = N1 - 1, j = N2 - 1; i >= 0; --i)
        {
            F[i] = F[i + 1];
            if (j >= 0 && word1[i] == word2[j])
                ++F[i], --j;
        }
        vector<int> result(N2, N1);
        int j = 0;
        for (int i = 0; i < N1 && j < N2; ++i)
        {
            if (word1[i] != word2[j] && j + 1 + F[i + 1] < N2)
                continue;
            result[j] = i, ++j;
            if (word1[i] == word2[j - 1])
                continue;
            ++i;
            while (i < N1 && j < N2)
                if (word1[i] == word2[j])
                    result[j] = i, ++j, ++i;
                else
                    ++i;
            if (j == N2)
                return result;
            else
                break;
        }
        if (j == N2)
            return result;
        return {};
    }
};
