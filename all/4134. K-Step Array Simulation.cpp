class Solution {
public:
    vector<int> simulateArray(vector<int>& nums, int K) {
        vector<int> result;
        int const N = nums.size();
        for (int k = 0; k < K; ++k)
        {
            result = nums;
            for (int i = 0; i < N; ++i)
            {
                if (i > 0 && nums[i] > nums[i - 1])
                    ++result[i];
                if (i < N - 1 && nums[i] <= nums[i + 1])
                    --result[i];
            }
            nums.swap(result);
        }
        return nums;
    }
};
