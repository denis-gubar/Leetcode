class Solution {
public:
    long long countConsistent(vector<int>& nums) {
        int const N = nums.size();
        vector<int> leftB(N), rightB(N);
        stack<int> S;
        for (int i = 0; i < N; ++i) 
        {
            while (!S.empty() && nums[S.top()] >= nums[i]) 
                S.pop();
            leftB[i] = S.empty() ? 0 : S.top() + 1;
            S.push(i);
        }
        while (!S.empty())
            S.pop();
        for (int i = N - 1; i >= 0; --i) 
        {
            while (!S.empty() && nums[S.top()] > nums[i]) 
                S.pop();
            rightB[i] = S.empty() ? N - 1 : S.top() - 1;
            S.push(i);
        }
        vector<int> left(N, 0), right(N, N - 1);
        for (int k = 0; k < 20; ++k) 
        {
            int last_not = -1;
            for (int i = 0; i < N; ++i) 
                if (((nums[i] >> k) & 1) == 0)
                    last_not = i;
                else
                    left[i] = max(left[i], last_not + 1);
            last_not = N;
            for (int i = N - 1; i >= 0; --i)
                if (((nums[i] >> k) & 1) == 0)
                    last_not = i;
                else
                    right[i] = min(right[i], last_not - 1);
        }
        long long result = 0;
        for (int i = 0; i < N; i++) 
        {
            int L = max(leftB[i], left[i]);
            int R = min(rightB[i], right[i]);
            if (L <= i && i <= R)
                result += 1LL * (i - L + 1) * (R - i + 1);
        }
        return result;
    }
};
