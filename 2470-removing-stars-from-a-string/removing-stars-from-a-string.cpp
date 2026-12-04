class Solution {
public:
    string removeStars(string s) {
        string cpy = "";
        for (auto c : s) {
            if (c == '*') cpy.pop_back();
            else cpy += c;
        }
        return cpy;
    }
};
