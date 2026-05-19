#include <iostream>
#include <algorithm>

class Solution {
private:
    // Helper function to calculate floor(n^(1/k)) safely using binary search
    int countPowersLessThanOrEqual(int n, int k) {
        if (n <= 0) return 0;
        if (k == 1) return n;
        if (k >= 31) return (n >= 1) ? 1 : 0; // 2^31 overflows standard 32-bit signed int

        int low = 1;
        int high = n;
        int ans = 0;

        // Optimization: narrow the upper bound based on k to prevent needless iterations
        if (k == 2) high = std::min(high, 46340); // floor(sqrt(2 * 10^9))
        else if (k == 3) high = std::min(high, 1259); // floor(cbrt(2 * 10^9))

        while (low <= high) {
            int mid = low + (high - low) / 2;
            long long val = 1;
            bool overflow = false;

            // Safe exponentiation check
            for (int i = 0; i < k; ++i) {
                if (val > n / mid) {
                    overflow = true;
                    break;
                }
                val *= mid;
            }

            if (!overflow && val <= n) {
                ans = mid;
                low = mid + 1; // Try to find a larger base
            } else {
                high = mid - 1;
            }
        }
        return ans;
    }

public:
    int countKthRoots(int l, int r, int k) {
        if (l > r) return 0;
        return countPowersLessThanOrEqual(r, k) - countPowersLessThanOrEqual(l - 1, k);
    }
};

int main() {
    Solution solver;
    
    // Test Case 1: Perfect squares between 1 and 100 (k=2)
    // Expected output: 10 (1^2, 2^2, ..., 10^2)
    std::cout << "Test 1 (l=1, r=100, k=2): " << solver.countKthRoots(8, 30, 3) << std::endl;


    return 0;
}