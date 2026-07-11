class Solution {
public:
    int maxDigitRange(vector<int>& nums) {
        int result = 0;
        int const N = nums.size();
        vector<int> A(N);
        for (int i = 0; i < N; ++i)
        {
            string s = to_string(nums[i]);
            A[i] = *max_element(s.begin(), s.end()) - *min_element(s.begin(), s.end());
        }
        int MAX = *max_element(A.begin(), A.end());
        for (int i = 0; i < N; ++i)
            if (A[i] == MAX)
                result += nums[i];
        return result;
    }
};
