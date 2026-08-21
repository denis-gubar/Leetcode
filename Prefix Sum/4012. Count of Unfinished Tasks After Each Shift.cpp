static long long A[100'002];
class Solution {
public:
    vector<int> countTasks(vector<int>& tasks, vector<int>& shifts) {
        int const T = tasks.size(), S = shifts.size();
        vector<int> result(S);
        A[0] = 0;
        for (int i = 0; i < T; ++i)
            A[i + 1] = A[i] + tasks[i];
        A[T + 1] = A[T] + (1LL << 30);
        long long completed = 0;
        for (int i = 0; i < S; ++i)
        {
            int newPos = upper_bound(&A[0], &A[0] + T + 2, completed + shifts[i]) - &A[0] - 1;
            int unfinished = T - newPos;
            result[i] = unfinished;
            completed += shifts[i];
            if (completed >= A[T])
                completed = 0;
        }
        return result;
    }
};
