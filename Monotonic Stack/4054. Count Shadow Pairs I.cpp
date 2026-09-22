class Solution {
public:
    long long shadowPairs(vector<int>& nums) {
        long long result = 0;
        int const N = nums.size();
        stack<pair<int, int>> S;
        for (int i = 0; i < N; ++i)
        {
            while (!S.empty() && S.top().first > nums[i])
                S.pop();
            int x = 0;
            if (!S.empty() && S.top().first == nums[i])
                x = S.top().second;

            result += S.size() - x;
            if (!S.empty() && S.top().first == nums[i])
                S.push({ nums[i], x + 1 });
            else
                S.push({nums[i], 1});
        }
        return result;
    }
};
