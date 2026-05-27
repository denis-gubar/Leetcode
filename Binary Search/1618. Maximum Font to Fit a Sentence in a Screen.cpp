/**
 * // This is the FontInfo's API interface.
 * // You should not implement it, or speculate about its implementation
 * class FontInfo {
 *   public:
 *     // Return the width of char ch when fontSize is used.
 *     int getWidth(int fontSize, char ch);
 *     
 *     // Return Height of any char when fontSize is used.
 *     int getHeight(int fontSize)
 * };
 */
class Solution {
public:
    int maxFont(string text, int W, int H, vector<int>& fonts, FontInfo fontInfo) {
        int const N = fonts.size();
        auto check = [&](int pos) -> bool
            {
                if (fontInfo.getHeight(fonts[pos]) > H)
                    return false;
                long long total = 0;
                for (char c : text)
                    total += fontInfo.getWidth(fonts[pos], c);
                return total <= W;
            };
        int a = -1, b = N;
        while(a + 1 < b)
        {
            int m = (a + b) / 2;
            if (check(m))
                a = m;
            else
                b = m;
        }
        return a < 0 ? a : fonts[a];
    }
};
