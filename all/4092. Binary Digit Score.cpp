class Solution {
public:
    int calculateScore(unsigned int a, unsigned int b) {
        int x = popcount(a), y = popcount(b);
        if (x >= y)
            return x * y;
        return y / x;
    }
};
