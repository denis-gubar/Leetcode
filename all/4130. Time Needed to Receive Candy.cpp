class Solution {
public:
    int candyDistribution(int numAdults, int numChildren) {
        int result = 0;
        int adults = numAdults;
        int children = numChildren + 1;
        while (children > 0) 
        {
            int giveChildren = min(children, 8);
            int giveAdults = min(adults, 4);
            int unusedForChildren = 8 - giveChildren;
            int unusedForAdults = 4 - giveAdults;
            children -= giveChildren;
            adults -= giveAdults;
            int extraChildren = min(children, unusedForAdults);
            int extraAdults = min(adults, unusedForChildren);
            children -= extraChildren;
            adults -= extraAdults;
            if (children == 0)
                return result;
            result += 5;
        }
        return result;
    }
};
