class Solution {
public:
    int sumOfGoodIntegers(int n, int k) {
        int result = 0;
        for (int x = 1; x <= 200; ++x)
            if (abs(n - x) <= k && (n & x) == 0)
                result += x;
        return result;
    }
};
