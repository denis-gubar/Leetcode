class Solution {
public:
    vector<int> maxProductPair(vector<int>& nums, int target) {
        vector<int> result{};
        int const N = nums.size();
        for(int i = 0; i < N; ++i)
            for(int j = 0; j < N; ++j)
                if (nums[i] + nums[j] == target && nums[i] > nums[j])
                {
                    if (result.empty() || nums[result[0]] * nums[result[1]] < nums[i] * nums[j])
                        result = { i, j };
                }
        if (result.empty())
            result = { -1, -1 };
        return result;
    }
};
