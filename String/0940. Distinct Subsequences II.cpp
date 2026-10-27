static int F[26];
static int const MOD = 1'000'000'007;
class Solution {
public:
    int distinctSubseqII(string s) {
        int result = 1;
        memset(F, 0, sizeof(F));
        for (char c : s)
        {
            int prev = result;
            result <<= 1;
            result -= F[c - 'a'];
            if (result >= MOD)
                result -= MOD;
            else if (result < 0)
                result += MOD;
            F[c - 'a'] = prev;
        }
        --result;
        if (result < 0)
            result += MOD;
        return result;
    }
};
