class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        std::unordered_map<int, size_t> store;

        for (auto i = 0; i < nums.size(); ++i) {
            store[nums[i]] = i;
        }

        for (auto &itr : operations) {
           nums[store[itr[0]]] = itr[1];
           store[itr[1]] = store[itr[0]];
           store.erase(itr[0]);
        }

        return nums;
    }
};
