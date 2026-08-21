class Solution {
public:
    int minPenalty(int period, vector<int>& lights, vector<int>& arrivalTime) {
        int result = 0;
        int const N = arrivalTime.size();
        int L = *max_element(lights.begin(), lights.end());
        for (int x : arrivalTime)
        {
            int r = x % period;
            if (r >= L)
                result = max(result, period - r);
        }
        return result;
    }
};
