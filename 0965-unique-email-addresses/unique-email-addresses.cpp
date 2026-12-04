class Solution {
public:
    int numUniqueEmails(vector<string>& emails) {
        std::unordered_set<string> unique;

        for (auto &email : emails) {
            string cpy;
            size_t i = 0;
            while(email[i]!='@') {
                char c = email[i];
                if (c == '+') {i = email.find('@'); break;}
                else if (c !='.') cpy.push_back(c);
                ++i;
            }
            cpy += email.substr(i);
            
            unique.insert(cpy);
        }

        return unique.size();
    }
};
