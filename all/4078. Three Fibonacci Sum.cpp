class Solution {
public:
    bool threeFibonacciSum(int N) {
        vector<int> F = { 0, 1, 1 };
        int sum = 2;
        while (sum < N)
        {
            sum -= F[F.size() - 3];
            F.push_back(F[F.size() - 1] + F[F.size() - 2]);
            sum += F.back();
        }
        return sum == N;
    }
};
