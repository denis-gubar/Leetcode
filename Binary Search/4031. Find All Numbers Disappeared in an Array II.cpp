class Solution {
public:
    vector<vector<int>> findDisappearedNumbers(vector<int>& nums, int lower, int upper) {
        vector<vector<int>> result;
        vector<bool> F(upper + 1);
        for (int x : nums)
            if (x >= lower && x <= upper)
                F[x] = true;
        for (int i = lower; i <= upper; ++i)
            if (!F[i])
            {
                int j = i;
                while (j + 1 <= upper && !F[j + 1])
                    ++j;
                result.push_back({ i, j });
                i = j;
            }
        return result;
    }
};
