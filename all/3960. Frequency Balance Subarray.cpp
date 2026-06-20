class Solution {
public:
    int getLength(vector<int>& nums) {
        int const N = nums.size();
        for (int length = N; length > 1; --length)
        {
            unordered_map<int, int> M;
            map<int, int> X;
            for (int pos = 0; pos < N; ++pos)
            {                
                int x = ++M[nums[pos]];
                if (pos < length - 1)
                    continue;
                if (pos == length - 1)
                {
                    for (auto [key, value] : M)
                        ++X[value];
                }
                else
                {
                    if (x > 1)
                    {
                        if (--X[x - 1] == 0)
                            X.erase(X.find(x - 1));
                    }
                    ++X[x];
                    int y = M[nums[pos - length]];
                    if (--X[y] == 0)
                        X.erase(X.find(y));
                    if (--M[nums[pos - length]] == 0)
                        M.erase(M.find(nums[pos - length]));
                    else
                        ++X[y - 1];
                }
                if (X.size() == 1 && X.begin()->first > 1 && X.begin()->second == 1)
                    return length;
                if (X.size() == 2)
                {
                    if (X.begin()->first * 2 == prev(X.end())->first)
                        return length;
                }
            }
        }
        return 1;
    }
};
