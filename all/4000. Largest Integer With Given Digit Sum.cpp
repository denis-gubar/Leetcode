class Solution {
public:
    int largestInteger(int N, int S) {
        int result = -1;
        for (int i = 0; i < 100'000; ++i)
        {
            if (to_string(i).size() > N)
                break;
            int sum = 0;
            int x = i;
            while (x > 0)
            {
                sum += x % 10;
                x /= 10;
            }
            if (sum == S)
                result = i;
        }
        return result;
    }
};
