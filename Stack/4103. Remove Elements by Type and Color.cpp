class Solution {
public:
    struct Data {
        int type;
        int color;
        int count;
    };
    bool canRemoveAll(vector<int>& types, vector<int>& colors, vector<int>& groupSize) {
        int const N = types.size();
        vector<Data> S;
        S.reserve(N);
        for (int i = 0; i < N; ++i) 
        {
            int const& t = types[i];
            int const& c = colors[i];
            int const& required_size = groupSize[t];
            if (required_size == 1)
                continue;
            if (!S.empty() && S.back().type == t && S.back().color == c)
            {
                ++S.back().count;
                if (S.back().count == required_size)
                    S.pop_back();
            }
            else
                S.emplace_back(t, c, 1);
        }
        return S.empty();
    }
};
