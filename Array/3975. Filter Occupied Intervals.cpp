class Solution {
public:
    enum EventType
    {
        start = -1,
        end = 1,
    };
    vector<vector<int>> filterOccupiedIntervals(vector<vector<int>>& I, int freeStart, int freeEnd) {
        vector<vector<int>> result;
        int const N = I.size();
        result.reserve(N);
        vector<pair<int, int>> events;
        events.reserve(2 * N);
        for (vector<int> const& INT : I)
        {
            events.push_back({ INT[0], EventType::start });
            events.push_back({ INT[1], EventType::end });
        }
        sort(events.begin(), events.end());                
        vector<vector<int>> I2;
        I2.reserve(N);
        int balance = 0;
        int START = -5, END = -5;
        for (pair<int, int> event : events)
        {
            balance -= event.second;
            if (balance == 1 && event.second == EventType::start)
                START = event.first;
            else if (balance == 0)
            {
                END = event.first;
                if (I2.empty() || I2.back()[1] + 1 < START)
                    I2.push_back(vector<int>{START, END});
                else if (I2.back()[1] < END)
                    I2.back()[1] = END;
            }
        }
        for (vector<int> const& INT : I2)
        {
            int const& START = INT[0];
            int const& END = INT[1];
            if (END < freeStart || START > freeEnd)
            {
                result.push_back(INT);
                continue;
            }
            if (START < freeStart && END >= freeStart)
                result.push_back(vector<int>{START, freeStart - 1});
            if (START <= freeEnd && END > freeEnd)
                result.push_back(vector<int>{freeEnd + 1, END});
        }
        return result;
    }
};
