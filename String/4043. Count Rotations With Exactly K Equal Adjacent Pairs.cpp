class Solution {
public:
    int countRotations(string s, int K) {
        int result = 0;
        int const N = s.size();
        for (int i = 0; i < N; ++i)
        {
            int score = 0;
            for (int j = 1; j < N; ++j)
                if (s[j - 1] == s[j])
                    ++score;
            result += score == K;
            rotate(s.begin(), s.begin() + 1, s.end());
        }
        return result;
    }
};
