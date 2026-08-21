class Solution {
public:
    string rearrangeString(string s, char x, char y) {
        string result;
        int const X = count(s.begin(), s.end(), x);
        int const Y = count(s.begin(), s.end(), y);
        for (int i = 0; i < Y; ++i)
            result += y;
        for (int i = 0; i < X; ++i)
            result += x;
        for (char c : s)
            if (c != x && c != y)
                result += c;
        return result;
    }
};
