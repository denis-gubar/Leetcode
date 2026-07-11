class Solution {
public:
    bool isMiddleElementUnique(vector<int>& nums) {
        int const N = nums.size();
        unordered_map<int, int> M;
        for (int x : nums)
            ++M[x];
        return M[nums[N / 2]] == 1;
    }
};