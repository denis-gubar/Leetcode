class Solution {
public:
    long long countValidSubstrings(string s) {
        int const N = s.length();

        vector<int> B;
        vector<int> C;
        vector<int> Next_BC(N, N);
        B.reserve(N);
        C.reserve(N);

        int current_bc_c = N;

        for (int i = N - 1; i >= 0; --i)
        {
            if (s[i] == 'c')
                C.push_back(i);
            else if (s[i] == 'b') 
            {
                B.push_back(i);
                if (!C.empty())
                    current_bc_c = min(current_bc_c, C.back());
            }
            Next_BC[i] = current_bc_c;
        }
        long long result = 0;
        int right = N;
        for (int i = N - 1; i >= 0; --i) 
        {
            if (s[i] == 'a') 
            {
                if (Next_BC[i] < N)
                    right = min(right, Next_BC[i]);
            }
            result += right - i;
        }
        return result;
    }
};
