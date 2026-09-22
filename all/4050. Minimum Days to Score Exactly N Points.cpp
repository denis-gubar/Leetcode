static int F[100'001];
class Solution {
public:
    int minDays(int N) {
        if (N == 0) return 0;
        vector<pair<int, int>> A;
        A.reserve(10'000);
        for (int k = 1; ; ++k)
        {
            int score = k * (k + 1) / 2;
            if (score > N) break;
            A.push_back({ score, k });
        }
        memset(F, 101, sizeof(F));
        int const INF = F[0];
        F[0] = 0;
        for (int i = 0; i <= N; ++i)
        {
            if (F[i] == INF)
                continue;
            for (const auto& x : A)
            {
                int score = x.first;
                int days = x.second;
                if (i + score > N)
                    break;
                int cost = (i == 0) ? days : (days + 1);
                if (F[i] + cost < F[i + score])
                    F[i + score] = F[i] + cost;
            }
        }
        return F[N];
    }
};
