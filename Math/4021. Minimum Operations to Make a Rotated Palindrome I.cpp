class Solution {
public:
    int minOperations(string s) {
        int result = 1 << 20;
        int const N = s.size();
        for (int i = 0; i < N; ++i)
        {
            int current = i;
            for (int a = 0, b = N - 1; a < b; ++a, --b)
            {
                int x = abs(s[a] - s[b]);
                current += min(x, 26 - x);
            }
            result = min(result, current);
            rotate(s.begin(), s.begin() + 1, s.end());
        }
        return result;
    }
};
