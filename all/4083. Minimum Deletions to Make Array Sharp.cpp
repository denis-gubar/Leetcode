class Solution {
public:
    int minDeletions(vector<int>& nums) {
        return distance(unique(nums.begin(), nums.end()), nums.end());
    }
};
