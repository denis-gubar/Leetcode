class Solution {
public:
    bool repeatedStringMatch(string a, string b, int x, int y) {
        int const NA = a.size(), NB = b.size();
        long long const lenA = 1LL * NA * x;
        long long const lenB = 1LL * NB * y;
        if (lenB > lenA)
            return false;
        long long L = lcm(NA, NB);
        long long checkLen = min(lenB, L);
        for (int s = 0; s < NA && s + lenB <= lenA; ++s)
        {
            bool flag = true;
            for (long long i = 0; i < checkLen; ++i) 
                if (a[(s + i) % NA] != b[i % NB]) 
                {
                    flag = false;
                    break;
                }
            if (flag) 
                return true;
        }
        return false;
    }
};
