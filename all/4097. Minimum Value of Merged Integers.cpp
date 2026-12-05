class Solution {
public:
    int minMergedInteger(vector<int>& nums) {
        int result = 1 << 30;
        int const N = nums.size();
        for (int i = 0; i < N; i += 2)
        {
            int x = stoi(to_string(nums[i]) + to_string(nums[i + 1]));
            result = min(result, x);
        }
        return result;
    }
};
