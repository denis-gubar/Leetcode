class Solution {
public:
    int secondsBetweenTimes(string startTime, string endTime) {
		auto parse = [](string const& s)
			{
				int result = 0;
				result += (s[0] - '0') * 36000;
				result += (s[1] - '0') * 3600;
				result += (s[3] - '0') * 600;
				result += (s[4] - '0') * 60;
				result += (s[6] - '0') * 10;
				result += (s[7] - '0');
				return result;
			};
		int a = parse(startTime), b = parse(endTime);
		int result = b - a;
		if (result < 0)
			result += 1440;
		return result;
    }
};
