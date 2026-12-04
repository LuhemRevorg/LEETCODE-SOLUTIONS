class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        string curr_prefix = strs[0];
        auto comparePrefix = [&](size_t idx) {
            auto &s1 = strs[idx];
            size_t i = 0;
            while(i < s1.length() && s1[i] == curr_prefix[i]) ++i;
            return i;
        };

        size_t pref_max = strs[0].length();

        for (auto idx = 1; idx < strs.size(); ++idx) {
            pref_max = std::min(pref_max, comparePrefix(idx));
        }

        return curr_prefix.substr(0, pref_max);

    }
};
