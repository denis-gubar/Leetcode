class Solution {
public:
    int findMirrorException(vector<int>& nums) {
        for (int x : nums)
        {
            string s = to_string(x);
            reverse(s.begin(), s.end());
            if (find(nums.begin(), nums.end(), stoi(s)) == nums.end())
                return x;
        }
        return -1;
    }
};
