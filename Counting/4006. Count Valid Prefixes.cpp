class Solution {
public:
    int countValidPrefixes(string s) {
        int result = 0;
        array A{ 0, 0 };
        for (char c : s)
        {
            ++A[c - '0'];
            if (abs(A[0] - A[1]) < 2)
                ++result;
        }
        return result;
    }
};
