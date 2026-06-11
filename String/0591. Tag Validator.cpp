class Solution {
public:
    bool isValid(string code) {
        int const N = code.size();
        string const CDATA_PREFIX = "<![CDATA[";
        int const CP = CDATA_PREFIX.size();
        string const CDATA_SUFFIX = "]]>";
        stack<string> openTags;
        bool isGood = false;
        for (int i = 0; i < N; ++i)
        {
            char const& c = code[i];
            if (i + CP <= N &&
                equal(code.begin() + i, code.begin() + i + CP, CDATA_PREFIX.begin(), CDATA_PREFIX.end()))
            {
                int pos = code.find(CDATA_SUFFIX, i + CDATA_PREFIX.size());
                if (pos == string::npos || !isGood)
                    return false;
                i = pos + CDATA_SUFFIX.size() - 1;
                continue;
            }
            if (c == '<')
            {
                int pos = code.find('>', i + 1);
                if (pos == string::npos)
                    return false;
                bool isClosed = code[i + 1] == '/';
                int length = pos - i - 1 - isClosed;
                if (length < 1 || length > 9)
                    return false;
                for (int j = i + 1 + isClosed; j < pos; ++j)
                    if (code[j] < 'A' || code[j] > 'Z')
                        return false;
                string tagName = code.substr(i + 1 + isClosed, length);
                if (isClosed)
                {
                    if (openTags.empty() || openTags.top() != tagName)
                        return false;
                    openTags.pop();
                    if (openTags.empty())
                        return isGood && pos + 1 == N;
                }
                else
                {
                    openTags.push(tagName);
                    isGood = true;
                }
                i = pos;
            }
            else if (!isGood)
                return false;
        }
        return false;
    }
};
