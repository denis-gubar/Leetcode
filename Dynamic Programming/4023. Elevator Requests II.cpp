static long long F[1'501][1'501];
class Solution {
public:
    long long elevatorRequests(int n, int start, vector<int>& requests) {
        if (find(requests.begin(), requests.end(), start) == requests.end())
            requests.push_back(start);
        sort(requests.begin(), requests.end());
        int const N = requests.size();
        int pos = find(requests.begin(), requests.end(), start) - requests.begin();
        memset(F, 10, sizeof(F));
        auto update = [](long long& x, long long value) -> void
            {
                if (x > value)
                    x = value;
            };
        F[pos][pos] = 0;
        for(int length = 2; length <= N; ++length)
            for (int a = 0; a < N; ++a)
                for(int k = 0, b = a - length + 1; k < 2; ++k, b += 2 * (length - 1))
                    if (b >= 0 && b < N)
                    {
                        int delta = 2 * (a < b) - 1;
                        update(F[a][b], F[a + delta][b] + 1LL * (N - length + 1) * abs(requests[a + delta] - requests[a]));
                        update(F[a][b], F[b][a + delta] + 1LL * (N - length + 1) * abs(requests[b] - requests[a]));
                    }
        return min(F[0][N - 1], F[N - 1][0]);
    }
};
