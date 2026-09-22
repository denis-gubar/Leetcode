class Solution {
public:
    bool isPalindromic(string s) {
        string x;
        for (char c : s)
            x += bitset<8>(c).to_string();
        string t(x);
        reverse(t.begin(), t.end());
        return x == t;
    }
};
