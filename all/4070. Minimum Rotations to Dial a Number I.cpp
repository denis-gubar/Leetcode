class Solution {
public:
    int minRotations(string s) {
        int result = 0;
        int pos = 0;
        for (char ch : s) 
        {
            int newPos = ch - '0';
            int delta = abs(pos - newPos);
            result += min(delta, 10 - delta);
            pos = newPos;
        }
        return result;
    }
};
