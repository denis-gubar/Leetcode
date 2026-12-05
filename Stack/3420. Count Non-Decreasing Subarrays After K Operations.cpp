static int const MAX_N = 100'000;
static long long prefix[MAX_N + 1];
static int NGE[MAX_N]; 
class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int K) {
        int const N = nums.size();
        prefix[0] = 0;
        for (int i = 0; i < N; ++i) 
            prefix[i + 1] = prefix[i] + nums[i];
        stack<int> S;
        for (int i = N - 1; i >= 0; --i)
        {
            while (!S.empty() && nums[S.top()] < nums[i]) 
                S.pop();
            NGE[i] = S.empty() ? N : S.top();
            S.push(i);
        }
        long long result = 0;
        long long cost = 0;
        deque<int> D;
        int b = -1;
        vector<int> newHighs;
        for (int a = 0; a < N; ++a)
        {
            while (b + 1 < N)
            {
                int const next = b + 1;
                long long const deficit = D.empty() ? 0 : max(0, nums[D.back()] - nums[next]);
                if (cost + deficit > K) 
                    break;
                cost += deficit;
                if (D.empty() || nums[next] >= nums[D.back()]) 
                    D.push_back(next);
                b = next;
            }
            result += b - a + 1;
            if (a > b) continue;
            D.pop_front();
            newHighs.clear();
            int const p1 = D.empty() ? b + 1 : D.front();            
            for (int pos = a + 1; pos < p1; pos = NGE[pos]) 
                newHighs.push_back(pos);
            for (int i = newHighs.size() - 1; i >= 0; --i) 
                D.push_front(newHighs[i]);
            cost -= 1LL * nums[a] * (p1 - a) - (prefix[p1] - prefix[a]);
            for (int i = 0; i < newHighs.size(); ++i)
            {
                int const left = newHighs[i];
                int const right = (i + 1 < newHighs.size()) ? newHighs[i + 1] : p1;
                cost += 1LL * nums[left] * (right - left) - (prefix[right] - prefix[left]);
            }
        }
        return result;
    }
};
