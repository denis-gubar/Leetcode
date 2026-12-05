class Solution {
public:
    int minOperations(vector<int>& nums) {
        int const N = nums.size();
        if (N < 3) 
            return -1;
        int const MAXV = 2'001;
        int const INF = 1 << 25;
        vector<vector<int>> left(N, vector<int>(MAXV, INF));
        vector<vector<int>> right(N, vector<int>(MAXV, INF));
        for (int x = 1; x < MAXV; ++x)
            left[0][x] = abs(nums[0] - x);
        for (int i = 1; i < N; ++i) 
        {
            int current_min = INF;
            for (int x = 1; x < MAXV; ++x) 
            {
                if (x > 1)
                    current_min = min(current_min, left[i - 1][x - 1]);
                if (current_min < INF)
                    left[i][x] = abs(nums[i] - x) + current_min;
            }
        }
        for (int x = 1; x < MAXV; ++x)
            right[N - 1][x] = abs(nums[N - 1] - x);

        for (int i = N - 2; i >= 0; --i) 
        {
            int current_min = INF;
            for (int x = 1; x < MAXV; ++x) 
            {
                if (x > 1)
                    current_min = min(current_min, right[i + 1][x - 1]);
                if (current_min < INF)
                    right[i][x] = abs(nums[i] - x) + current_min;
            }
        }
        int result = INF;
        for (int x = 1; x <= N - 2; ++x) 
            for (int H = 1; H < MAXV; ++H) 
                if (left[x][H] < INF && right[x][H] < INF) 
                {
                    int cost = left[x][H] + right[x][H] - abs(nums[x] - H);
                    result = min(result, cost);
                }
        return result >= INF ? -1 : result;
    }
};
