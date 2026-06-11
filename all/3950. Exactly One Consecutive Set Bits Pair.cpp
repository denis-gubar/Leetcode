class Solution {
public:
    bool consecutiveSetBits(int n) {
        bitset<20> A(n);
        string s = A.to_string();
        int const N = s.size();
        string t = s;
        reverse(t.begin(), t.end());
        if (s.find("111") != string::npos)
            return false;
        return s.find("11") == 18 - t.find("11");
    }
};