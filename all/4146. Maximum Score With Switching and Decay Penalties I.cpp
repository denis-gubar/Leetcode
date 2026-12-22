class Solution {
public:
    long long maxScore(vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay) {
        int const N = events.size();
        long long const INF = -(1LL << 60);
        // F[s][k] = max score ending at current step in state s with run length k
        vector<vector<long long>> F(3, vector<long long>(N + 1, INF));
        for (int s = 0; s < 3; ++s)
            F[s][1] = events[0][s];
        for (int i = 1; i < N; ++i) 
        {
            vector<vector<long long>> NF(3, vector<long long>(N + 1, INF));
            for (int s = 0; s < 3; ++s) 
            {
                for (int k = 1; k <= i; ++k) 
                {
                    if (F[s][k] == INF) 
                        continue;
                    long long x = F[s][k] + events[i][s] - 1LL * decay[s] * k;
                    if (x > NF[s][k + 1]) 
                        NF[s][k + 1] = x;
                }
                // Switch from state t to state s: new run length 1, penalty = transitionCost[t][s]
                for (int t = 0; t < 3; ++t) 
                {
                    if (t == s) continue;
                    long long best = INF;
                    for (int k = 1; k <= i; ++k)
                        if (F[t][k] > best) 
                            best = F[t][k];
                    if (best == INF) 
                        continue;
                    long long x = best + events[i][s] - 1LL * transitionCost[t][s];
                    if (x > NF[s][1]) 
                        NF[s][1] = x;
                }
            }
            F = move(NF);
        }
        long long result = INF;
        for (int s = 0; s < 3; ++s)
            for (int k = 1; k <= N; ++k)
                if (F[s][k] > result) 
                    result = F[s][k];
        return result;
    }
};
