static long long F[1'001][1'001];
static long long A[1'001];
class Solution {
public:
    long long maxSubArray(vector<int> const& nums, int L, int R)
    {
        int const N = nums.size();
        long long result = LLONG_MIN;
        deque<int> D;
        for (int i = 1; i <= N; ++i) 
        {
            int idx = i - L;
            if (idx >= 0)
            {
                while (!D.empty() && A[D.back()] >= A[idx])
                    D.pop_back();
                D.push_back(idx);
            }
            while (!D.empty() && D.front() < i - R)
                D.pop_front();
            if (!D.empty())
                result = max(result, A[i] - A[D.front()]);
        }
        return result;
    }
    long long maximumSum(vector<int>& nums, int M, int L, int R) {
        int const N = nums.size();
        A[0] = 0;
        for (int i = 0; i < N; ++i)
            A[i + 1] = A[i] + nums[i];
        memset(F, -10, sizeof(F));
        long long const INF = F[0][0];
        for (int i = 0; i <= N; ++i)
            F[i][0] = 0;
        auto update = [](long long& x, long long value)
            {
                if (x < value)
                    x = value;
            };
        M = min(M, N / L);
        for (int k = 1; k <= M; ++k)
        {
            deque<long long> D;
            for (int i = N - L; i >= 0; --i)
            {
                int idx = i + L;
                if (idx <= N && F[idx][k - 1] != INF)
                {
                    while (!D.empty() && A[D.back()] + F[D.back()][k - 1] <= A[idx] + F[idx][k - 1])
                        D.pop_back();
                    D.push_back(idx);
                }
                if (!D.empty() && D.front() > i + R)
                    D.pop_front();
                F[i][k] = F[i + 1][k];
                if (!D.empty())
                    update(F[i][k], A[D.front()] + F[D.front()][k - 1] - A[i]);
            }
        }
        long long result = INF;
        for (int k = 1; k <= M; ++k)
            result = max(result, F[0][k]);
        return result;
    }
};
