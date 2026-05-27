class Solution {
public:
    struct Trie
    {
        void add(string const& s)
        {
            Trie* node = this;
            for (char c : s)
            {
                auto it = node->children.find(c);
                if (it == node->children.end())
                    node->children[c] = new Trie();
                node = node->children[c];
            }
            ++node->count;
        }
        int search(string const& s)
        {
            Trie* node = this;
            for (char c : s)
            {
                auto it = node->children.find(c);
                if (it == node->children.end())
                    return 0;
                node = node->children[c];
            }
            return node->count;
        }
        size_t count;
        unordered_map<char, Trie*> children;
    };

    vector<int> countWordOccurrences(vector<string>& chunks, vector<string>& queries) {
        int const Q = queries.size();
        vector<int> result(Q);
        chunks.back() += '$';
        bool isSeparator = true;
        bool isHyphen = false;
        string buffer;
        buffer.reserve(100'000);
        Trie T;
        for(string const& s : chunks)
            for (char c : s)
            {
                if ('a' <= c && c <= 'z')
                {
                    if (isHyphen)
                        buffer += '-';
                    isSeparator = false;
                    isHyphen = false;
                    buffer += c;
                }
                else if (c == '-')
                {
                    if (!isSeparator && isHyphen)
                        isSeparator = true, isHyphen = false;
                    if (!isSeparator)
                        isHyphen = true;                    
                }
                else
                {
                    isSeparator = true;
                    isHyphen = false;
                }
                if (isSeparator && !buffer.empty())
                {
                    T.add(buffer);
                    buffer.clear();
                }
            }
        for (int q = 0; q < Q; ++q)
            result[q] = T.search(queries[q]);
        return result;
    }
};
