class Solution {
public:
    int firstMatchingIndex(string s) {
        auto n = s.length();
        for (auto i = 0; i < 1 +  n / 2; ++i) {
            if (s[i] == s[n-1-i]) return i;
        }
        return -1;
    }
};
