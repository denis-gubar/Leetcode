class Solution {
public:
    int minSelection(vector<vector<int>>& availableIntervals, vector<vector<int>>& targetIntervals) {
        int const T = targetIntervals.size();
        sort(targetIntervals.begin(), targetIntervals.end(), [](auto const& a, auto const& b)
            {
                return a[0] < b[0];
            });
        vector<vector<int>> mergedTargets;
        mergedTargets.reserve(T);
        for (auto const& target : targetIntervals)
            if (mergedTargets.empty() || mergedTargets.back()[1] < target[0])
                mergedTargets.push_back(target);
            else
                mergedTargets.back()[1] = max(mergedTargets.back()[1], target[1]);
        sort(availableIntervals.begin(), availableIntervals.end(), [](auto const& a, auto const& b) {
            return a[0] < b[0];
            });
        int result = 0;
        int aPos = 0;
        int tPos = 0;
        int currentX = mergedTargets[0][0];
        int const N = availableIntervals.size();
        int const NT = mergedTargets.size();
        while (tPos < NT) 
        {
            int maxEnd = -1;
            while (aPos < N && availableIntervals[aPos][0] <= currentX) 
            {
                maxEnd = max(maxEnd, availableIntervals[aPos][1]);
                ++aPos;
            }
            if (maxEnd < currentX)
                return -1;
            ++result;
            while (tPos < NT)
            {
                if (mergedTargets[tPos][1] <= maxEnd)
                    ++tPos;
                else if (mergedTargets[tPos][0] <= maxEnd)
                {
                    currentX = maxEnd;
                    break;
                }
                else 
                {
                    currentX = mergedTargets[tPos][0];
                    break;
                }
            }
        }
        return result;
    }
};
