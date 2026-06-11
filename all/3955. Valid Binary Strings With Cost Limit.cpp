class Solution {
public:
    vector<string> generateValidStrings(int N, int K) {
        vector<string> result;
        result.reserve(1 << N);
        string buffer;
        for (unsigned int mask = 0; mask < (1 << N); ++mask)
        {
            buffer.clear();
            int sum = 0;
            for (int k = 0; k < N; ++k)
                if (mask & (1 << k))
                    buffer += '1', sum += k;
                else
                    buffer += '0';
            if (sum <= K && buffer.find("11") == string::npos)
                result.push_back(buffer);
        }
        return result;
    }
};
