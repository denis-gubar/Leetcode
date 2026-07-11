class Solution {
public:
    int countValidSubarrays(vector<int>& nums, int D) {
        int result = 0;
        int const N = nums.size();
        for (int L = 0; L < N; ++L)
        {
            long long sum = 0;
            for (int R = L; R < N; ++R)
            {
                sum += nums[R];
                if (sum % 10 == D && to_string(sum)[0] == D + '0')
                    ++result;
            }
        }
        return result;
    }
};
