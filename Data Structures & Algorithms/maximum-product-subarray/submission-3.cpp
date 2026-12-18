class Solution {
public:
    int maxProduct(vector<int>& nums) {
        if (nums.size() == 1) return nums[0];

        int global_max = INT_MIN;
        int max_product = nums[0];
        int min_product = nums[0];

        for (int i=1; i<nums.size(); i++) {
            int c1 = nums[i];
            int c2 = max_product * nums[i];
            int c3 = min_product * nums[i];

            max_product = max({c1,c2,c3});
            min_product = min({c1,c2,c3});

            global_max = max({global_max, max_product});

        }

        return global_max;

    }
};
