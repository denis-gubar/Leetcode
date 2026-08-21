class Solution {
public:
    int elevatorRequests(int n, vector<int>& requests) {
        int result = 0;
        int pos = 0;
        for(int x : requests)
            result += abs(x - pos), pos = x;
        return result;
    }
};