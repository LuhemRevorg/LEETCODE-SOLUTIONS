class Solution {
public:
    string simplifyPath(string path) {
        std::vector<string> stack;
        std::istringstream iss{path};
        stack.emplace_back("/");
        string token;

        while(std::getline(iss, token, '/')) {
    
            if (token == "..") {
                if (stack.size() > 1) stack.pop_back();    
            } else if (token.size()!=0 && token != "."){
                stack.emplace_back(token);
            }
            
        }
        if (stack.size() == 1) return "/";
        string ret = "";

        for (auto i = 1;i < stack.size(); ++i) {
            ret += "/";
            ret += stack[i];
        }

        return ret;
    }
};
