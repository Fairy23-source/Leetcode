
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        long long a = nums[0];
        long long b = nums[1];
        long long c = nums[nums.size() - 2];
        long long d = nums[nums.size() - 1];

        long long x = 100000;

        return max({a * b * x, c * d * x, -a * d * x});
    }
};
