class Solution {
public:
    int countDominantElements(vector<int>& nums) {
        int result = 0;
        int const N = nums.size();
        if (N == 1)
            return 1;
        result = (nums[0] >= nums[1]) + (nums[N - 1] >= nums[N - 2]);
        for (int i = 1; i < N - 1; ++i)
            result += nums[i] * 2 >= nums[i - 1] + nums[i + 1];
        return result;
    }
};
