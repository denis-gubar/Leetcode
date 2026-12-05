class Solution {
public:
    int firstMatchingIndex(string s) {
        int const N = s.size();
        for (int a = 0, b = N - 1; a <= b; ++a, --b)
            if (s[a] == s[b])
                return a;
        return -1;
    }
};
