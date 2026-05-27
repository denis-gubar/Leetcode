class Solution {
public:
    int minimumSwaps(vector<int>& nums) {
        int result = 0;
        int const N = nums.size();
        int last = N - 1;
        while (last >= 0 && nums[last] == 0)
            --last;
        for(int i = 0; i <= last; ++i)
            if (nums[i] == 0)
            {
                swap(nums[i], nums[last]);
                ++result;
                while (last >= 0 && nums[last] == 0)
                    --last;
            }
        return result;
    }
}; 
