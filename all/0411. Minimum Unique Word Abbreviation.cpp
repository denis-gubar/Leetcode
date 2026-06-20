static unsigned int equalMask[1'000];
class Solution {
public:
    string minAbbreviation(string target, vector<string>& dictionary) {
        uint8_t const T = target.size();
        dictionary.resize(remove_if(dictionary.begin(), dictionary.end(), [T](string const& a)
            {
                return a.size() != T;
            }) - dictionary.begin());
        int const N = dictionary.size();
        memset(equalMask, 0, sizeof(equalMask));
        for (int i = 0; i < N; ++i)
            for (int k = 0; k < T; ++k)
                equalMask[i] |= (target[k] == dictionary[i][k]) << k;
        uint8_t best = T;
        string result = target;
        string current;
        current.reserve(T);
        for (unsigned int mask = 0; mask < (1 << T); ++mask)
        {
            bool isGoodMask = true;
            uint8_t weight = 0, count = 0;
            current.clear();
            for (int k = 0; k < T; ++k)
                if (mask & (1 << k))
                {
                    if (count > 0)
                    {
                        ++weight;
                        current += to_string(count);
                        count = 0;
                    }
                    ++weight;
                    current += target[k];
                }
                else
                    ++count;
            if (count > 0)
            {
                ++weight;
                current += to_string(count);
            }
            if (weight >= best)
                continue;
            for (int i = 0; isGoodMask && i < N; ++i)
                isGoodMask = (mask & equalMask[i]) != mask;
            if (!isGoodMask)
                continue;
            best = weight, result = current;
        }
        return result;
    }
};
