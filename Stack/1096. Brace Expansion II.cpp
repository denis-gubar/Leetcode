class Solution {
public:
    vector<vector<string>> S;
    vector<char> operations;
    void calc()
    {
        int a = S.size() - 2, b = S.size() - 1;
        if (operations.back() == '+')
        {
            S[a].reserve(S[a].size() + S[b].size());
            S[a].insert(S[a].end(), S[b].begin(), S[b].end());
        }
        else
        {
            vector<string> current;
            current.reserve(S[a].size() * S[b].size());
            for (string const& left : S[a])
                for (string const& right : S[b])
                    current.push_back(left + right);
            S[a].swap(current);
        }
        operations.pop_back();
        S.pop_back();
    }
    vector<string> braceExpansionII(string expression) {
        int const N = expression.size();
        operations.reserve(N);
        char prev = '$';
        for (int i = 0; i < N; ++i)
        {
            switch (expression[i])
            {
            case ',':
                while (!operations.empty() && operations.back() != '{')
                    calc();
                operations.push_back('+');
                break;
            case '{':
                if (prev != '{' && prev != ',' && prev != '$')
                    operations.push_back('*');
                operations.push_back('{');
                break;
            case '}':
                while (!operations.empty() && operations.back() != '{')
                    calc();
                operations.pop_back();
                break;
            default:
                if (prev == '}')
                    operations.push_back('*');
                string s;
                for (; i < N && expression[i] >= 'a' && expression[i] <= 'z'; ++i)
                    s += expression[i];
                S.push_back({ s });
                --i;
                break;
            }
            prev = expression[i];
        }
        while (!operations.empty())
            calc();
        vector<string> result = S.front();
        sort(result.begin(), result.end());
        result.resize(unique(result.begin(), result.end()) - result.begin());
        return result;
    }
};
