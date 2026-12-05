class Solution {
public:
    string decryptMessage(string s) {
        string result;
        int const N = s.size();
        result.reserve(N);
        int i = 0;
        while (i < N) 
        {
            int wordStart = i;
            while (s[i] != '#')
                ++i;
            int wordEnd = i;
            ++i;
            long long key = 0;
            while (i < N && s[i] != ' ') 
            {
                key = key * 10 + (s[i] - '0');
                ++i;
            }
            int shift = key % 26;
            for (int j = wordStart; j < wordEnd; ++j) 
            {
                char decrypted = 'a' + (s[j] - 'a' - shift + 26) % 26;
                result.push_back(decrypted);
            }
            if (i < N && s[i] == ' ') 
            {
                result.push_back(' ');
                ++i;
            }
        }
        return result;
    }
};
