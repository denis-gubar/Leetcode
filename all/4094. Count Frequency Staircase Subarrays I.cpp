class Solution {
public:
    int countStaircase(vector<int>& nums) {
        int const N = nums.size();
        vector<vector<int>> pos(100'001);
        for (int i = 0; i < N; ++i)
            pos[nums[i]].push_back(i);
        vector<int> posIdx(N);
        for (int value = 1; value <= 100'000; ++value)
            for (int idx = 0; idx < (int)pos[value].size(); ++idx)
                posIdx[pos[value][idx]] = idx;
        int result = 0;
        vector<int> idx(100'001, -1);
        vector<int> lastSet(100'001);
        int time = 0;
        vector<int> frequency(320);
        for (int i = 0; i < N; ++i)
        {
            ++time;
            int k = 0, badFrequency = 0;
            for (int j = i; j < N; ++j)
            {
                int const value = nums[j];
                if (lastSet[value] != time)
                {
                    ++k;
                    lastSet[value] = time;
                    idx[value] = k - 1;
                    frequency[k - 1] = 1;
                    if (k > 1) 
                        ++badFrequency;
                    if (k > 1)
                    {
                        int const si = posIdx[j];
                        if (si + k - 1 >= (int)pos[value].size())
                            break;
                    }
                }
                else
                {
                    int const id = idx[value];
                    ++frequency[id];
                    if (frequency[id] > id + 1)
                        break;
                    if (frequency[id] == id + 1) 
                        --badFrequency;
                }
                if (badFrequency == 0) 
                    ++result;
            }
        }
        return result;
    }
};
