class Solution {
public:
    int countConsistent(vector<int>& nums) {
        int result = 0;
        int const N = nums.size();
        for (int i = 0; i < N; ++i)
        {
            int x = 127, y = 101;
            for (int j = i; j < N; ++j)
            {
                x = x & nums[j], y = min(y, nums[j]);
                result += x == y;
            }
        }
        return result;
    }
};
