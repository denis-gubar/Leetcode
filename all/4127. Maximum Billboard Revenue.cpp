static long long LEFT[100'000];
static long long RIGHT[100'000];
class Solution {
public:
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        int const N = positions.size();
        // LEFT[i] = max revenue using cities 0..i with gap constraint
        memset(LEFT, 0, sizeof(LEFT));
        for (int i = 0; i < N; ++i) 
        {
            long long target = 1LL * positions[i] - gap;
            int j = static_cast<int>(upper_bound(positions.begin(), positions.begin() + i, target)
                - positions.begin()) - 1;
            long long take = 1LL * revenue[i] + (j >= 0 ? LEFT[j] : 0);
            long long skip = (i > 0 ? LEFT[i - 1] : 0);
            LEFT[i] = max(take, skip);
        }
        // RIGHT[i] = max revenue using cities i..n-1 with gap constraint
        memset(RIGHT, 0, sizeof(RIGHT));
        for (int i = N - 1; i >= 0; --i) {
            long long target = 1LL * positions[i] + gap;
            int j = (lower_bound(positions.begin() + i + 1, positions.end(), target)
                - positions.begin());
            long long take = 1LL * revenue[i] + (j < N ? RIGHT[j] : 0);
            long long skip = (i < N - 1 ? RIGHT[i + 1] : 0);
            RIGHT[i] = max(take, skip);
        }
        long long result = LEFT[N - 1];
        for (int x = 0; x < N; ++x) 
        {
            long long left = 1LL * positions[x] - 2LL * gap;
            int left_end = static_cast<int>(upper_bound(positions.begin(), positions.begin() + x, left)
                - positions.begin()) - 1;
            long long right = 1LL * positions[x] + 2LL * gap;
            int right_start = (lower_bound(positions.begin() + x + 1, positions.end(), right)
                - positions.begin());
            long long total = 1LL * boost * revenue[x];
            if (left_end >= 0) 
                total += LEFT[left_end];
            if (right_start < N) 
                total += RIGHT[right_start];
            result = max(result, total);
        }
        return result;
    }
};
