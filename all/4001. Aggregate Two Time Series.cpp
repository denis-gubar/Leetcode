class Solution {
public:
    vector<vector<int>> aggregateTimeSeries(vector<vector<int>>& series1, vector<vector<int>>& series2) {
        vector<vector<int>> result;
        int const N1 = series1.size(), N2 = series2.size();
        result.reserve(N1 + N2);
        int a = 0, b = 0;
        int next1 = series1[a][1], next2 = series2[b][1];
        while(a < N1 || b < N2)
        {
            if (a < N1 && b < N2)
            {
                if (series1[a][0] == series2[b][0])
                {
                    result.push_back({ series1[a][0], next1 + next2 });
                    ++a, ++b;
                    next1 = a == N1 ? 0 : series1[a][1], next2 = b == N2 ? 0 : series2[b][1];
                }
                else if (series1[a][0] < series2[b][0])
                {
                    result.push_back({ series1[a][0], next1 + next2 });
                    ++a;
                    next1 = a == N1 ? 0 : series1[a][1];
                }
                else
                {
                    result.push_back({ series2[b][0], next1 + next2 });
                    ++b;
                    next2 = b == N2 ? 0 : series2[b][1];
                }
            }
            else if (a == N1)
            {
                result.push_back({ series2[b][0], next1 + next2 });
                ++b;
                next2 = b == N2 ? 0 : series2[b][1];
            }
            else
            {
                result.push_back({ series1[a][0], next1 + next2 });
                ++a;
                next1 = a == N1 ? 0 : series1[a][1];
            }
        }
        return result;
    }
};
