class Solution {
public:
    vector<string> subdomainVisits(vector<string>& cpdomains) {
        std::unordered_map<string, unsigned long long> store;

        for (auto &s : cpdomains) {
            std::istringstream iss{s};
            int visits;
            string domain;
            iss >> visits;
            iss >> domain;
            // check if visits >= 0 
            store[domain] += visits;
            size_t pos;
            while((pos = domain.find(".")) != std::string::npos) {
                domain = domain.substr(pos + 1);
                store[domain] += visits;
            }
        }

        std::vector<string> ret;

        for (auto &[key, val] : store) {
            ret.emplace_back(to_string(val) + " " + key);
        }

        return ret;


    }
};
