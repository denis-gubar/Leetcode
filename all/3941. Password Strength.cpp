class Solution {
public:
    int passwordStrength(string password) {
        unordered_set<char> S1, S2, S3, S5;
        string const S = "!@#$";
        for (char c : password)
            if ('a' <= c && c <= 'z')
                S1.insert(c);
            else if ('A' <= c && c <= 'Z')
                S2.insert(c);
            else if ('0' <= c && c <= '9')
                S3.insert(c);
            else if (S.find(c) != string::npos)
                S5.insert(c);
        return S1.size() * 1 + S2.size() * 2 + S3.size() * 3 + S5.size() * 5;
    }
};
