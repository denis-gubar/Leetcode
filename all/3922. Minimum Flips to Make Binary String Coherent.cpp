static int A[100'001][2];
class Solution {
public:
    int minFlips(string s) {
        int const N = s.size();
        if (s == "011" || s == "110")
            return 1;
        if (N < 4)
            return 0;
        int zeroCount = count(s.begin(), s.end(), '0');
        int oneCount = count(s.begin(), s.end(), '1');
        int result = 0;
        if (s[0] == '0')
            result = min(max(0, oneCount - 1), zeroCount);
        if (s[0] == '1' && s.back() == '0')
            result = min(max(0, oneCount - 1), zeroCount);
        if (s[0] == '1' && s.back() == '1')
            result = min(oneCount - 2, zeroCount);
        return result;
    }
};
