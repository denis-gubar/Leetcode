class Solution {
public:
    long long maxRatings(vector<vector<int>>& units) {
        long long result = 0;
        int const N = units.size(), M = units[0].size();
        long long delta = 0;
        vector<int> A;
        A.reserve(N);
        for (vector<int>& u : units)
        {
            if (u.size() > 1)
            {
                sort(u.begin(), u.end());
                u.resize(2);
                delta += u[1] - u[0];
            }
            A.push_back(u[0]);
            result += u[0];
        }
        if (M == 1 || N == 1)
            return result;
        sort(A.begin(), A.end());
        if (A[0] == A[1])
        {
            int bestDelta = 100'000;
            for (int i = 0; i < N; ++i)
                if (units[i][0] == A[0])
                    bestDelta = min(bestDelta, units[i][1] - units[i][0]);
                else
                    bestDelta = min(bestDelta, units[i][1] - A[0]);
            return result + delta - bestDelta;
        }
        else
        {
            int x = A[1] - A[0];
            int bestDelta = 100'000;
            int bestDelta2 = 100'000;
            for (int i = 0; i < N; ++i)
                if (units[i][0] == A[0])
                    bestDelta = min(bestDelta, units[i][1] - units[i][0]);
                else if (units[i][0] == A[1])
                    bestDelta2 = min(bestDelta2, units[i][1] - units[i][0]);                     
                else
                    bestDelta = min(bestDelta, units[i][1] - A[0]);
            return max(result + delta - bestDelta, result + delta - x - bestDelta2);
        }
        return result;
    }
};
