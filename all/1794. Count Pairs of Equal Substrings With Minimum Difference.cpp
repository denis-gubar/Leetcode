static int F[26];
class Solution {
public:
    int countQuadruples(string firstString, string secondString) {
        int result = 0, best = 1 << 20;
        int const N1 = firstString.size(), N2 = secondString.size();
        memset(F, -1, sizeof(F));
        for (int i = 0; i < N2; ++i)
            F[secondString[i] - 'a'] = i;
        for(int i = 0; i < N1; ++i)
            if (F[firstString[i] - 'a'] >= 0)
            {
                if (i - F[firstString[i] - 'a'] == best)
                    ++result;
                else if (i - F[firstString[i] - 'a'] < best)
                    result = 1, best = i - F[firstString[i] - 'a'];
            }
        return result;
    }
};
