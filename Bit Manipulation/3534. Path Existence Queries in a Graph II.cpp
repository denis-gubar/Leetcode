static int F[100'000][20];
class Solution {
public:
    vector<int> pathExistenceQueries(int n, vector<int>& nums, int maxDiff, vector<vector<int>>& queries) {
        int const QN = queries.size();
        vector<int> result(QN);
        if (maxDiff == 0)
        {
            for (int q = 0; q < QN; ++q)
            {
                int const& V = queries[q][0];
                int const& U = queries[q][1];
                if (V == U)
                    result[q] = 0;
                else
                    result[q] = 2 * (nums[V] == nums[U]) - 1;
            }
            return result;
        }
        vector<int> A(nums);
        sort(A.begin(), A.end());
        A.resize(unique(A.begin(), A.end()) - A.begin());
        int const N = A.size();
        unordered_map<int, int> I;
        for (int i = 0; i < N; ++i)
            I[A[i]] = i;
        deque<int> Q;
        for (int V = 0; V < N; ++V)
        {
            Q.push_back(V);
            while (A[V] - A[Q.front()] > maxDiff)
            {
                F[Q.front()][0] = (A[Q.front()] == A[V - 1]);
                F[Q.front()][1] = V - 1;
                if (F[Q.front()][0])
                {
                    for (int i = 2; i < 20; ++i)
                        F[Q.front()][i] = F[Q.front()][i - 1];
                }
                Q.pop_front();
            }
        }
        while (!Q.empty())
        {
            F[Q.front()][0] = (A[Q.front()] == A[N - 1]);
            F[Q.front()][1] = N - 1;
            if (F[Q.front()][0])
            {
                for (int i = 2; i < 20; ++i)
                    F[Q.front()][i] = F[Q.front()][i - 1];
            }
            Q.pop_front();
        }
        for (int T = 1; T < 19; ++T)
        {
            bool flag = false;
            for (int V = 0; V < N; ++V)
                if (F[V][0] == 0)
                {
                    F[V][T + 1] = F[F[V][T]][T];
                    if (F[V][T + 1] == F[V][T])
                    {
                        F[V][0] = T;
                        for (int i = T + 2; i < 20; ++i)
                            F[V][i] = F[V][i - 1];
                    }
                    flag |= F[V][T + 1] != F[V][T];
                }
            if (!flag)
                break;
        }
        for (int q = 0; q < QN; ++q)
        {
            int const& QV = queries[q][0];
            int const& QU = queries[q][1];
            if (QV == QU)
                continue;
            int V = min(I[nums[QV]], I[nums[QU]]);
            int const U = max(I[nums[QV]], I[nums[QU]]);
            while (V != U)
            {
                if (F[V][1] >= U)
                {
                    V = U;
                    break;
                }
                int T = 2;
                while (T < F[V][0] && F[V][T] < U)
                    ++T;
                if (T >= F[V][0] && F[V][F[V][0]] < U)
                    break;
                result[q] += 1 << (T - 2);
                V = F[V][T - 1];
            }
            if (V != U)
                result[q] = -1;
            else
                ++result[q];
        }
        return result;
    }
};
