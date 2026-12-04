class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int,int> cnt;
        for (int x : nums) cnt[x]++;

        int n = nums.size();
        vector<vector<int>> bucket(n + 1);
        for (auto& [v, c] : cnt) bucket[c].push_back(v);

        vector<int> res;
        for (int f = n; f >= 1 && (int)res.size() < k; --f)
            for (int v : bucket[f]) {
                res.push_back(v);
                if ((int)res.size() == k) break;
            }
        return res;
}
};
