class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums) {        
        vector<int> result;
        map<int, int> M;
        for (int x : nums)
            ++M[x];
        while (!M.empty())
        {
            vector<int> A;
            for (auto [key, value] : M)
            {
                result.push_back(key);
                if (value == 1)
                    A.push_back(key);
                else
                    --M[key];
            }
            for (int x : A)
                M.erase(M.find(x));
        }
        return result;
    }
};
