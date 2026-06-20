class Solution {
public:
    char processStr(string s, long long K) {
        long long length = 0;
        int const N = s.size();
        for (int i = 0; i < N; ++i)
        {
            char const& c = s[i];
            if (c == '*')
                length = max(0LL, length - 1);
            else if (c == '#')
                length *= 2;
            else if (c != '%')
                ++length;
        }
        if (length <= K)            
            return '.';
        for (int i = N - 1; i >= 0; --i)
        {
            char const& c = s[i];
            if (c == '*')
                ++length;
            else if (c == '#')
            {
                length /= 2;
                if (length <= K)
                    K -= length;
            }
            else if (c == '%')
                K = length - 1 - K;
            else
            {
                --length;
                if (length == K)
                    return c;
            }
        }
        return '.';
    }
};
