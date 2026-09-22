class Solution {
public:
    struct Interval 
    {
        int L, R, weight, id;
    };
    struct State 
    {
        long long weight = 0;
        vector<int> indices = {};
    };
    vector<int> maximumWeight(vector<vector<int>>& intervals) {
        int const N = intervals.size();
        vector<Interval> A(N);
        for (int i = 0; i < N; ++i)
            A[i] = { intervals[i][0], intervals[i][1], intervals[i][2], i };
        sort(A.begin(), A.end(), [](Interval const& a, Interval const& b)
            {
                return a.R < b.R;
            });
        vector<int> ends(N);
        for (int i = 0; i < N; ++i)
            ends[i] = A[i].R;
        vector<vector<State>> F(N + 1, vector<State>(5));
        for (int i = 0; i < N; ++i)
        {
            int pos = lower_bound(ends.begin(), ends.end(), A[i].L) - ends.begin();
            for (int j = 0; j < 4; ++j)
            {
                State current = F[i][j + 1];
                State take = { A[i].weight + F[pos][j].weight, F[pos][j].indices};
                take.indices.push_back(A[i].id);
                if (take.weight >= current.weight)
                {
                    sort(take.indices.begin(), take.indices.end());
                    if (take.weight > current.weight || current.indices.empty() || take.indices < current.indices)
                        current = take;
                }
                F[i + 1][j + 1] = current;
            }
        }
        return F[N][4].indices;
    }
};
