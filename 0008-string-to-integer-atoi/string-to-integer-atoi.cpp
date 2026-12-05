class Solution {
public:
    int myAtoi(string s) {
        size_t i = 0, n = s.size();
        while (i < n && s[i] == ' ') ++i;

        int sign = 1;
        if (i < n && (s[i] == '+' || s[i] == '-')) {
            if (s[i] == '-') sign = -1;
            ++i;
        }

        long long result = 0;
        const long long mx = (long long)INT_MAX;
        const long long mn = (long long)INT_MIN;

        while (i < n && '0' <= s[i] && s[i] <= '9') {
            result = result * 10 + (s[i] - '0');
            if (sign * result > mx) return INT_MAX;
            if (sign * result < mn) return INT_MIN;
            ++i;
        }
        return (int)(sign * result);
    }
};
