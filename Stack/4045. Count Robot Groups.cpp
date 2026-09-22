class Solution {
public:
    struct Data {
        double pos;
        double speed;
        double merge_time;
    };
    int countGroups(vector<int>& position, vector<int>& speed, int distance) {
        int const N = position.size();
        if (N <= 1)
            return N;
        int i = 0;
        vector<Data> A;
        A.reserve(N);
        while (i < N)
        {
            int j = i;
            while (j + 1 < N && position[j + 1] - position[j] <= distance)
                j++;
            A.push_back({ (double)position[j], (double)speed[j], 1e20 });
            i = j + 1;
        }
        int const M = A.size();
        stack<Data> S;
        for (int i = M - 1; i >= 0; --i)
        {
            double current_position = A[i].pos;
            double current_speed = A[i].speed;
            while (!S.empty())
            {
                if (current_speed <= S.top().speed)
                    break;
                double t = max(0.0, (S.top().pos - current_position - distance) / (current_speed - S.top().speed));
                if (t <= S.top().merge_time)
                {
                    current_position = S.top().pos;
                    current_speed = S.top().speed;
                    S.pop();
                }
                else
                    break;
            }
            double finish_time = 1e20;
            if (!S.empty() && current_speed > S.top().speed)
                finish_time = max(0.0, (S.top().pos - current_position - distance) / (current_speed - S.top().speed));
            S.push({ current_position, current_speed, finish_time });
        }
        return S.size();
    }
};
