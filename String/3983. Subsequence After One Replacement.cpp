static int A[100'001];
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int const SN = s.size(), TN = t.size();
        A[TN] = SN;
        for (int i = TN - 1; i >= 0; --i)
            if (A[i + 1] > 0 && t[i] == s[A[i + 1] - 1])
                A[i] = A[i + 1] - 1;
            else
                A[i] = A[i + 1];
        if (A[0] == 0)
            return true;
        int prefix = 0;
        for (int i = 0; i < TN; ++i)
        {
            if (t[i] == s[prefix])
            {
                ++prefix;
                if (prefix >= A[i + 1])
                    return true;
            }
            else if (prefix + 1 >= A[i + 1])
                return true;
        }
        return false;
    }
};
