class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n, 1);
        map<int,int> hashmap;

        for (int i=n-1; i>=0; i--) {
            for (auto&& [index, kv]: std::views::enumerate(hashmap)) {
                auto& [key, val] = kv;
                if (nums[i] < key) {
                    hashmap[nums[i]] = val + 1;
                    dp[i] = val + 1;
                    
                    for (auto&& [i2, kv2]: std::views::enumerate(hashmap)) {
                        if (i2 >= index) break;
                        auto& [k2,v2] = kv2;
                        hashmap[k2] = max(hashmap[k2], val + 1);
                    }

                    break;
                }
            }
            if (dp[i] == 1) {
                hashmap[nums[i]] = 1;
            }
        }

        return *max_element(dp.begin(), dp.end());
    }
};
