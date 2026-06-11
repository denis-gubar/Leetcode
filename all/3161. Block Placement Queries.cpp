class Solution {
public:
    template<class T, typename OP>
    struct SegmentTree
    {
        template<class Iterator>
        SegmentTree(Iterator first, Iterator last, T neutral) : op(OP{}), neutral(neutral)
        {
            unsigned int distance = last - first;
            N = 1 << bit_width(distance - 1);
            Data = make_unique_for_overwrite<T[]>(2 * N - 1);
            copy(first, last, &Data[0] + (N - 1));
            fill(&Data[0] + (N - 1) + distance, &Data[0] + (2 * N - 1), neutral);
            unsigned int pos = N - 1;
            while (pos > 0)
            {
                --pos;
                Data[pos] = op(Data[2 * pos + 1], Data[2 * pos + 2]);
            }
        }
        void setBarrier(unsigned int idx)
        {
            unsigned int pos = idx + N - 1;
            Data[pos] = {0LL, 0LL, 0LL, -100'000LL};
            while (pos != 0)
            {
                pos = (pos - 1) / 2;
                Data[pos] = op(Data[2 * pos + 1], Data[2 * pos + 2]);
            }
        }
        //op[left, right)
        T calc(unsigned int left, unsigned int right)
        {
            T Left = neutral;
            T Right = neutral;
            int L = left + N - 1;
            int R = right + N - 2;
            while (L <= R)
            {
                if (L % 2 == 0)
                    Left = op(Left, Data[L]);
                L /= 2;
                if (R % 2 != 0)
                    Right = op(Data[R], Right);
                R = R / 2 - 1;
            }
            return op(Left, Right);
        }
        unsigned int N;
        OP op;
        T neutral;
        unique_ptr<T[]> Data;
    };
    struct Node
    {
        long long max_sum;
        long long prefix_sum;
        long long suffix_sum;
        long long sum;
    };
    vector<bool> getResults(vector<vector<int>>& queries) {
        int const Q = queries.size();
        vector<bool> result;
        result.reserve(Q);
        auto op = [](Node a, Node b) -> Node
            {
                Node result{ 0, 
                    max(a.prefix_sum, a.sum + b.prefix_sum), 
                    max(b.suffix_sum, a.suffix_sum + b.sum), 
                    a.sum + b.sum };
                result.max_sum = max({ a.suffix_sum + b.prefix_sum,
                    a.max_sum,
                    b.max_sum,
                    result.prefix_sum,
                    result.suffix_sum });
                return result;
            };
        int N = 0;
        for (vector<int> const& q : queries)
            N = max(N, 2 * q[1]);
        N += 2;
        vector<Node> A(N);
        for (int i = 1; i < N; i += 2)
            A[i] = { 1LL, 1LL, 1LL, 1LL };
        SegmentTree<Node, decltype(op)> ST(A.begin(), A.end(), {0LL, 0LL, 0LL, 0LL});
        for (int q = 0; q < Q; ++q)
        {
            int const& TYPE = queries[q][0];
            int const& X = queries[q][1];
            if (TYPE == 1)
            {
                ST.setBarrier(X * 2);
                continue;
            }
            int const& SX = queries[q][2];
            result.push_back(ST.calc(0, 2 * X + 1).max_sum >= SX);
        }
        return result;
    }
};
