class Solution {
public:
    vector<int> scoreValidator(vector<string>& events) {
        int score = 0, counter = 0;
        for(string const& e : events)
        {
            if (::isdigit(e[0]))
                score += e[0] - '0';
            else if (e == "W")
                ++counter;
            else if (e == "WD")
                ++score;
            else if (e == "NB")
                ++score;
            if (counter >= 10)
                break;
        }
        return vector<int>{score, counter};
    }
};