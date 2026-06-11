class Solution {
public:
    long long minEnergy(int N, int brightness, vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());
        long long time = 0;
        long long HWM = -(1LL << 40);
        for (vector<int> const& in : intervals)
        {
            int const START = max<long long>(HWM, in[0]);
            int const& END = in[1];
            if (START <= END)
                time += END - START + 1;
            HWM = max(HWM, END + 1LL);
        }
        return time * ((brightness + 2LL) / 3);
    }
};
