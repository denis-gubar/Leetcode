class Solution {
public:    
    vector<string> removeInvalidParentheses(string s) {
        vector<string> result;
        string clean(s);
        clean.clear();
        for (char c : s)
            if (c == ')' || c == '(')
                clean += c;
        int const realN = s.size();
        int const N = clean.size();
        auto check = [&](unsigned int mask) -> bool
            {
                int balance = 0;
                for(unsigned int k = 0; k < N; ++k)
                    if (mask & (1 << k))
                    {
                        balance += 1 - 2 * (clean[k] - '(');
                        if (balance < 0)
                            return false;
                    }
                return balance == 0;
            };
        auto build = [&](unsigned int mask) -> string
            {
                string result;
                for (unsigned int k = 0, realK = 0; realK < realN; ++k, ++realK)
                {
                    while (realK < realN && s[realK] != '(' && s[realK] != ')')
                        result += s[realK], ++realK;
                    if (mask & (1 << k))
                        result += s[realK];
                }
                return result;
            };
        auto iterate_kbits = [&](int K, int N) -> bool
            {
                bool isFound = false;
                //Gosper's Hack https://programmingforinsomniacs.blogspot.com/2018/03/gospers-hack-explained.html
                for (unsigned int mask = (1U << K) - 1U, limit = 1U << N; mask < limit;)
                {
                    //Process mask
                    if (check(mask))
                    {
                        isFound = true;
                        result.push_back(build(mask));
                    }

                    unsigned int C = mask & (0U - mask);
                    unsigned int R = mask + C;
                    mask = (((R ^ mask) >> 2U) / C) | R;
                }
                return isFound;
            };
        for (int K = N; K > 0; --K)
            if (iterate_kbits(K, N))
                break;
        sort(result.begin(), result.end());
        result.resize(unique(result.begin(), result.end()) - result.begin());
        if (result.empty())
            result.push_back(build(0U));
        return result;
    }
};
