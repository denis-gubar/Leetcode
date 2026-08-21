static long long F[16][1 << 16];
static int R[17][2];
class Solution {
public:
    long long elevatorRequests(int n, int start, vector<vector<int>>& requests) {
        long long result = 1LL << 50;
        sort(requests.begin(), requests.end());
        int const N = requests.size();
        requests.insert(requests.begin(), { 0, start });
        memset(F, 10, sizeof(F));
        long long const INF = F[0][0];
        auto update = [](long long& x, long long value)
            {
                if (x > value)
                    x = value;
            };
        for (int i = 0; i <= N; ++i)
            R[i][0] = requests[i][0], R[i][1] = requests[i][1];
        auto calc = [&](int floor, long long time, int V) -> long long
            {
                long long const A = R[V + 1][0];
                int const& F = R[V + 1][1];
                return max(time + abs(F - floor), A);
            };
        for (int V = 0; V < N; ++V)
            F[V][1 << V] = calc(start, 0, V);
        for (int k = 1; k < N; ++k)
            for (int V = 0; V < N; ++V)
                for (unsigned int mask = 0; mask < (1 << N); ++mask)
                    if (F[V][mask] < INF)
                        for(int U = 0; U < N; ++U)
                            if ((mask & (1 << U)) == 0)
                                update(F[U][mask | (1 << U)], calc(R[V + 1][1], F[V][mask], U));
        for (int V = 0; V < N; ++V)
            result = min(result, F[V][(1 << N) - 1]);
        return result;
    }
};
