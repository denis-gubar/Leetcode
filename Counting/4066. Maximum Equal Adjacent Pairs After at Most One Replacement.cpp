class Solution {
public:
    int maxEqualAdjacentPairs(vector<int>& nums) {
        int const N = nums.size();
        int result = 0;
        map<pair<int, int>, int> M;
        for (int i = 0; i < N - 1; ++i) 
            if (nums[i] == nums[i + 1])
                result++;
            else 
            {
                int const u = min(nums[i], nums[i + 1]);
                int const v = max(nums[i], nums[i + 1]);
                ++M[{u, v}];
            }
        int delta = 0;
        for (auto [key, value] : M)
            delta = max(delta, value);
        return result + delta;
    }
};
