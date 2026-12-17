class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        vector<int> left(n, 2), right(n, 2);
        left[0] = 1;
        right[n - 1] = 1;

        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = max(right[1] + 1, left[n - 2] + 1);

        for (int i = 1; i < n - 1; i++) {
            int l = i - 1;
            int r = i + 1;

            ans = max({ans, left[l] + 1, right[r] + 1});

            int gap = nums[r] - nums[l];
            if (gap % 2 == 0) {
                int diff = gap / 2;
                int currlen = 3;

                if ( l > 0 && nums[l] - nums[l - 1] == diff) {
                    currlen += left[l] - 1;
                }

                if (r < n - 1 && nums[r + 1] - nums[r] == diff) {
                    currlen += right[r] - 1;
                }

                ans = max(ans, currlen);
            }
        }

        return ans;
    }
};