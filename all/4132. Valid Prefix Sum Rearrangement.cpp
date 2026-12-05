class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums, long long K) {
        long long totalSum = accumulate(nums.begin(), nums.end(), 0LL);
        if (totalSum == K)
            return {};
        sort(nums.begin(), nums.end());
        int const N = nums.size();
        long long currentSum = 0;
        for (int i = 0; i < N; ++i)
        {
            if (currentSum + nums[i] == K) 
            {
                int j = i + 1;
                while (j < N && nums[j] == nums[i]) 
                    ++j;
                if (j < N)
                    swap(nums[i], nums[j]);
                else 
                {
                    int prev = i - 1;
                    while (prev >= 0 && nums[prev] == nums[i])
                        --prev;
                    if (prev >= 0) 
                    {
                        int oldVal = nums[prev];
                        swap(nums[prev], nums[i + 1]);
                        currentSum += nums[i] - oldVal;
                    }
                    else
                        return {};
                }
            }
            currentSum += nums[i];
        }
        return nums;
    }
};
