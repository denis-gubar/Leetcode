class Solution {
public:
    int minRange(int a, int b, int c) {
        array<int, 3> A = { a, b, c };
        sort(A.begin(), A.end());
        int result = A[2] - A[0];        
        int limit = 2 * A[2];
        queue<array<int, 3>> Q;
        set<array<int, 3>> visited;
        Q.push(A);
        visited.insert(A);
        while (!Q.empty())
        {
            array<int, 3> current = Q.front(); Q.pop();
            result = min(result, current[2] - current[0]);
            for (int i = 0; i < 3; ++i) 
            {
                array<int, 3> next = current;
                int sum_others = current[0] + current[1] + current[2] - current[i];
                if (sum_others > limit)
                    continue;
                next[i] = sum_others;
                sort(next.begin(), next.end());
                if (visited.find(next) == visited.end()) 
                {
                    visited.insert(next);
                    Q.push(next);
                }
            }
        }
        return result;
    }
};
