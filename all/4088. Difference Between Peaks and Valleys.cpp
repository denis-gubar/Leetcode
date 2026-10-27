class Solution {
public:
    int peakValleyDifference(vector<int>& nums) {
        int result = 0;
        int const N = nums.size();
        for (int i = 1; i < N - 1; ++i)
            if (nums[i] > nums[i - 1] && nums[i] > nums[i + 1])
                result += nums[i];
            else if (nums[i] < nums[i - 1] && nums[i] < nums[i + 1])
                result -= nums[i];
        return result;
    }
};
