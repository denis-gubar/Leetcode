class Solution {
public:
    vector<string> assignUmbrella(vector<int>& rain) {
        int const N = rain.size();
        vector<string> result(N, "None");
        int A = 0, B = 0;
        for (int i = 0; i < N; ++i)
        {
            bool isA = i < N - 1 && rain[i] == rain[i + 1] && rain[i] == 1;
            bool isB = rain[i] == 1;
            if (isA && isB)
            {
                if (A > B)
                    result[i] = "Bob", ++B;
                else
                    result[i] = "Alice", ++A;
            }
            else if (isA)
                result[i] = "Alice", ++A;
            else if (isB)
                result[i] = "Bob", ++B;
        }
        return result;
    }
};
