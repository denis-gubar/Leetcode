class Solution {
public:
    long long countValidSubstrings(string s) {
        long long result = 0;
        int const N = s.size();
        int a = 0, b = 0;
        while (b < N)
        {
            if (b > 1 && s[b] == 'c' && s[b - 1] == 'b' && s[b - 2] == 'a')
                a = b - 1;
            result += b - a + 1;
            ++b;
        }
        return result;
    }
};
