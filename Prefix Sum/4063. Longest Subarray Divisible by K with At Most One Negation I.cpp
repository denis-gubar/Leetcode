class Solution {
public:
    int longestSubarray(vector<int>& nums, int K) {
        int const N = nums.size();
        int result = 0;
        vector<bool> seenRemainders(K);
        for (int i = 0; i < N; ++i)
        {
            if (N - i <= result)
                break;
            long long prefix_sum = 0;
            for (int j = i; j < N; ++j)
            {
                prefix_sum += nums[j];
                int const y = (2 * nums[j] % K + K) % K;
                seenRemainders[y] = true;
                int const x = (prefix_sum % K + K) % K;
                if (x == 0 || seenRemainders[x])
                    result = max(result, j - i + 1);
            }
            for (int j = i; j < N; ++j)
            {
                int y = (2 * nums[j] % K + K) % K;
                seenRemainders[y] = false;
            }
        }
        return result;
    }
};
