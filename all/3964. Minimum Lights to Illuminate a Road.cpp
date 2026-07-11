static int A[100'001];
class Solution {
public:
    int minLights(vector<int>& lights) {
        int result = 0;
        int const N = lights.size();
        memset(A, 0, sizeof(A));
        for (int i = 0; i < N; ++i)
        {
            int const& X = lights[i];
            if (X > 0)
                ++A[max(0, i - X)], --A[min(N, i + X + 1)];
        }
        int count = 0;
        int balance = 0;
        for (int i = 0; i < N; ++i)
        {
            balance += A[i];
            if (balance == 0)
                ++count;
            else
                result += (count + 2) / 3, count = 0;
        }
        result += (count + 2) / 3;
        return result;
    }
};
