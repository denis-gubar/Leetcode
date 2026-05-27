class Solution {
public:
    int minOperations(vector<int>& nums) {
        int const N = nums.size();
        vector<int> A(nums);
        bool flag = true;
        int pos = find(A.begin(), A.end(), 0) - A.begin();
        for (int i = 0; flag && i < N; ++i)
            if (A[(pos + i) % N] != i)
                flag = false;
        int result = 1 << 20;
        if (flag)
        {
            if (pos == 0)
                return 0;
            result = min(pos, N - pos + 2);
        }
        reverse(A.begin(), A.end());
        flag = true;
        pos = find(A.begin(), A.end(), 0) - A.begin();
        for (int i = 0; flag && i < N; ++i)
            if (A[(pos + i) % N] != i)
                flag = false;
        if (flag)
        {
            if (pos == 0)
                return 1;
            result = min(result, min(N - pos, pos) + 1);
        }
        if (result == (1 << 20))
            return -1;
        return result;
    }
};
