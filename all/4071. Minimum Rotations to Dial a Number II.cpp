class Solution {
public:
    int minRotations(int N, string s) {
        if (N == 0) return 0;
        int pos = 0;
        int minResult = 0;
        auto calc = [](int pos, int newPos)
            {
                int delta = abs(pos - newPos);
                return min(delta, 10 - delta);
            };
        for (int i = 0; i < N; ++i) 
        {
            minResult += calc(pos, s[i] - '0');
            pos = s[i] - '0';
        }
        int result = minResult;
        for (int k = 0; k < N; ++k) 
        {
            int current = minResult;
            int pos = (k == 0) ? 0 : (s[k - 1] - '0');
            current -= calc(pos, s[k] - '0');
            current += calc(pos, s[N - 1] - '0');
            result = min(result, current);
        }
        return result;
    }
};
