class Solution {
public:
    vector<int> check(vector<int> nums)
    {
        vector<int> result(15);
        sort(nums.begin(), nums.end());
        do
        {
            vector<int> current(15);
            for (int i = 0; i < 15; ++i)
            {
                int bit = 14 - i;
                for (int x : nums)
                {
                    if ((x >> bit) & 1)
                        ++current[i];
                    else
                        break;
                }
            }
            if (result < current)
                result = current;
        } while(next_permutation(nums.begin(), nums.end()));
        return result;
    }
    vector<int> largestPower(vector<int>& nums) {
        vector<int> result(15);
        int const N = nums.size();
        vector<vector<int>> buckets;
        buckets.push_back(nums);        
        for (int i = 0; i < 15; ++i) 
        {
            int bit = 14 - i;
            vector<vector<int>> next_categories;
            bool flag = false;
            for (size_t j = 0; j < buckets.size(); ++j)
            {
                if (flag)
                    next_categories.push_back(move(buckets[j]));
                else 
                {
                    vector<int> has_bit, no_bit;
                    has_bit.reserve(N);
                    no_bit.reserve(N);
                    for (int num : buckets[j])
                    {
                        if ((num >> bit) & 1)
                            has_bit.push_back(num);
                        else
                            no_bit.push_back(num);
                    }
                    if (no_bit.empty()) 
                    {
                        result[i] += has_bit.size();
                        next_categories.push_back(move(has_bit));
                    }
                    else 
                    {
                        result[i] += has_bit.size();
                        if (!has_bit.empty())
                            next_categories.push_back(move(has_bit));
                        next_categories.push_back(move(no_bit));
                        flag = true;
                    }
                }
            }
            buckets = move(next_categories);
        }
        return result;
    }
};
