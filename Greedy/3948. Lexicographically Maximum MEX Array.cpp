class Solution {
public:
    vector<int> maximumMEX(vector<int>& nums) {
        int const N = nums.size();
        vector<int> result;
        int start = 0;
        unordered_map<int, vector<int>> A;
        for (int i = N - 1; i >= 0; --i)
            A[nums[i]].push_back(i);
        while (start < N)
        {
            unordered_map<int, int> M;
            int bestMEX = -1, best = start;
            for (int MEX = 0; ; ++MEX)
            {
                while (!A[MEX].empty() && A[MEX].back() < start)
                    A[MEX].pop_back();
                if (A[MEX].empty())
                {
                    result.push_back(MEX);
                    start = best + 1;
                    break;
                }
                best = max(best, A[MEX].back());                
            }            
        }
        return result;
    }
};
