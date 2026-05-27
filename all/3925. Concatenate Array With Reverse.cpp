class Solution {
public:
    vector<int> concatWithReverse(vector<int>& nums) {
        vector<int> result(nums);
        copy(nums.rbegin(), nums.rend(), back_inserter(result));
        return result;
    }
};
