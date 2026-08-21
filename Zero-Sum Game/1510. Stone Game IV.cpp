static int F[100'001];
static bool isInit = false;
static void init()
{
    if (!isInit)
    {
        isInit = true;        
        memset(F, 0, sizeof(F));
        F[0] = 2;
    }
}
class Solution {
public:
	int calc(int n)
	{
		if (!F[n])
		{
			F[n] = 2;
			for (int x = sqrt(n); x > 0; --x)
				F[n] = min(F[n], 3 - calc(n - x * x));
		}
		return F[n];
	}
	bool winnerSquareGame(int n) {
		init();		
		return calc(n) == 1;
	}
};