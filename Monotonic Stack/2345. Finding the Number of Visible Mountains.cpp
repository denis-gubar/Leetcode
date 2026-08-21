class Solution {
public:
    int visibleMountains(vector<vector<int>>& peaks) {
        stack<int> S;
        int const N = peaks.size();
        auto left = [](vector<int> const& a) -> int
            {
                return a[0] - a[1];
            };
        auto right = [](vector<int> const& a) -> int
            {
                return a[0] + a[1];
            };
        sort(peaks.begin(), peaks.end(), [&left](vector<int> const& a, vector<int> const& b) -> bool
            {
                return pair<int, int>(left(a), a[0]) < pair<int, int>(left(b), b[0]);
            });
        for (int i = 0; i < N; ++i)
        {
            while (!S.empty() && left(peaks[i]) == left(peaks[S.top()]))
                S.pop();
            if (!S.empty() && right(peaks[S.top()]) < right(peaks[i]) || S.empty())
                S.push(i);
        }
        int result = 0;
        while (!S.empty())
        {
            int const pos = S.top(); S.pop();
            if (pos > 0 && peaks[pos] == peaks[pos - 1])
                continue;
            ++result;
        }
        return result;
    }
};
