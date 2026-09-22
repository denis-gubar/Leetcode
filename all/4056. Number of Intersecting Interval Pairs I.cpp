class Solution {
public:
    int countIntersectingIntervals(vector<vector<int>>& intervals) {
        int result = 0;
        int const N = intervals.size();
        for (int i = 0; i < N; ++i)
            for (int j = i + 1; j < N; ++j)
                result += max(intervals[i][0], intervals[j][0]) <= min(intervals[i][1], intervals[j][1]);
        return result;
    }
};
