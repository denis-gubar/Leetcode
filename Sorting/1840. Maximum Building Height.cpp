class Solution {
public:
    int maxBuilding(int MAX_N, vector<vector<int>>& R) {
        int result = 0;
        R.push_back({ 1, 0 });
        sort(R.begin(), R.end());
        if (R.back()[0] < MAX_N)
            R.push_back({ MAX_N, MAX_N - 1 });
        int const N = R.size();
        for (int i = 1; i < N; ++i)
            R[i][1] = min(R[i][1], R[i - 1][1] + R[i][0] - R[i - 1][0]);
        for (int i = N - 1; i > 0; --i)
            R[i - 1][1] = min(R[i - 1][1], R[i][1] + R[i][0] - R[i - 1][0]);
        for (int i = 1; i < N; ++i)
        {
            int const a = min(R[i - 1][1], R[i][1]);
            int const b = max(R[i - 1][1], R[i][1]);
            int const length = R[i][0] - R[i - 1][0];
            result = max(result, b + (length - b + a) / 2);
        }            
        return result;
    }
};
