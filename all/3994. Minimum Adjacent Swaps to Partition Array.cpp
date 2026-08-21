static int const MOD = 1'000'000'007;
class Solution {
public:
    int minAdjacentSwaps(vector<int>& nums, int A, int B) {
        int const N = nums.size();
        long long result = 0;
        int lessA = 0, greaterB = 0;
        for (int i = 0; i < N; ++i)
            if (nums[i] < A)
                ++lessA;
            else if (nums[i] > B)
                ++greaterB;
        vector<int> nums2;
        nums2.reserve(N);
        int pos = 0;
        for (int i = 0; i < N; ++i)
            if (nums[i] < A)
            {
                result += i - pos;
                ++pos;
                nums2.push_back(nums[i]);
            }
        for (int i = 0; i < N; ++i)
            if (nums[i] >= A)
                nums2.push_back(nums[i]);
        pos = N - 1;
        for(int i = N - 1; i >= 0; --i)
            if (nums2[i] > B)
            {
                result += pos - i;
                --pos;
            }
        return result % MOD;
    }
};
