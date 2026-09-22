static long long F[500][500];
class Solution {
public:
    long long elevatorRequests(int n, int start, vector<vector<int>>& requests) {
        sort(requests.begin(), requests.end(), [](vector<int> const& a, vector<int> const& b)
            {
                return a[1] < b[1];
            });
        int const N = requests.size();
        int best = 0;
        for (int i = 0; i < N; ++i)
            best = max(best, requests[i][0]);
        long long a = best - 1, b = 1LL * n * N + best;
        auto distance = [&requests, start](int a, int b) -> int
            {
                int x = a < 0 ? start : requests[a][1];
                int y = b < 0 ? start : requests[b][1];
                return abs(x - y);
            };
        auto update = [](long long& x, long long value) -> void
            {
                if (x > value)
                    x = value;
            };
        auto calc = [N, &distance, &update, &requests](long long m) -> bool
            {
                memset(F, 10, sizeof(F));
                long long const INF = F[0][0];
                for (int a = 0; a < N; ++a)
                    F[a][a] = 0;
                for (int length = 2; length <= N; ++length)
                    for (int a = 0; a < N; ++a)
                        for (int k = 0, b = a - length + 1; k < 2; ++k, b += 2 * (length - 1))
                            if (b >= 0 && b < N)
                            {
                                int delta = 2 * (a < b) - 1;
                                long long newF = F[a + delta][b] + distance(a + delta, a);
                                if (newF + requests[a][0] <= m && F[a][b] > newF)
                                    F[a][b] = newF;
                                newF = F[b][a + delta] + distance(b, a);
                                if (newF + requests[a][0] <= m && F[a][b] > newF)
                                    F[a][b] = newF;
                            }
                return min(distance(0, -1) + F[0][N - 1], distance(N - 1, -1) + F[N - 1][0]) <= m;
            };
        while (a + 1 < b)
        {
            long long m = (a + b) / 2;
            if (m >= best && calc(m))
                b = m;
            else
                a = m;
        }
        return b;
    }
};
