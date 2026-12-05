class Solution {
public:
    long long minimumMaxValue(int N, int index, int value) {
        if (value == 1)
            return -1;
        long long p = 2;
        if (value % 2 != 0) 
        {
            p = value;
            for (long long i = 3; i * i <= value; i += 2)
                if (value % i == 0) 
                {
                    p = i;
                    break;
                }
        }
        if (index > 0) 
        {
            if (value == p)
                return -1;
            if (value % 2 == 0) 
            {
                if (value < 2LL * index + 2) 
                    return -1;
            }
            else 
            {
                if (value < 2LL * (index - 1) + p + 2) 
                    return -1;
            }
        }
        long long x = N - 1 - index;
        if (x == 0)
            return value;
        if (value % 2 == 0)
            return value + 2 * x;
        return value + p + 2 * (x - 1);
    }
};
