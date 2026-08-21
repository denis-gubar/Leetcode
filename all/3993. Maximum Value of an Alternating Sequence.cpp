class Solution {
public:
    long long maximumValue(int N, int S, int M) {
        if (N == 1)
            return S;
        return S + 1LL * (M - 1) * (N / 2) + 1;
    }
};
