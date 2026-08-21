class Solution {
public:
    int kthDigit(long long K) {
        if (K < 10)
            return K;
        int length = 1;
        long long count = 9;
        long long start = 1;
        while (K > length * count)
        {
            K -= length * count;
            ++length;
            count *= 10;
            start *= 10;
        }
        string s = std::to_string(start + (K - 1) / length);
        int i = (K - 1) % length;
        if (i + 1 == length && (s[length - 2] - '0') % 2 == 1)
            return 9 - (s[i] - '0');
        return s[i] - '0';
    }
};
