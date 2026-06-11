static int A[2'000];
class Solution {
public:
    bool splitArray(vector<int>& nums) {
        int const N = nums.size();
        A[0] = 0;
        unordered_map<int, vector<int>> MA, M;
        for (int i = 0; i < N - 1; ++i)
            MA[A[i + 1] = A[i] + nums[i]].push_back(i), M[nums[i]].push_back(i);
        int suffixSum = 0;
        for (int suffix = N - 1, maxPrefix = suffix - 6; suffix >= 6; --suffix, --maxPrefix)
        {
            suffixSum += nums[suffix];
            MA[A[suffix]].pop_back();
            M[nums[suffix - 1]].pop_back();
            if (MA[A[suffix]].empty())
                MA.erase(MA.find(A[suffix]));
            if (M[nums[suffix - 1]].empty())
                M.erase(M.find(nums[suffix - 1]));
            if (auto it = MA.find(suffixSum); it != MA.end())
            {
                for (int prefix : it->second)
                {
                    if (prefix > maxPrefix)
                        break;
                    int innerSum = A[suffix - 1] - A[prefix + 2];
                    int delta = innerSum - 2 * suffixSum;
                    if (auto it = M.find(delta); it != M.end())
                        for (int x : it->second)
                            if (x > prefix + 2 && x < suffix - 2 && A[x] - A[prefix + 2] == suffixSum)
                                return true;
                }
            }
        }
        return false;
    }
};
