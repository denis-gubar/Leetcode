class Solution {
public:
    double minPrice(vector<int>& prices, vector<int>& discounts) {
        double result = 0;
        int const P = prices.size(), D = discounts.size();
        sort(prices.begin(), prices.end());
        sort(discounts.begin(), discounts.end());
        for (int i = P - 1, j = D - 1; i >= 0; --i, --j)
        {
            int discount = 0;
            if (j >= 0)
                discount = discounts[j];
            result += 1.0 * prices[i] * (100 - discount) / 100;
        }
        return result;
    }
};
