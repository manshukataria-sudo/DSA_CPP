#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://leetcode.com/problems/maximum-candies-allocated-to-k-children/
 * TC = O(N * log N)
 * SC = O(1)
  */
class Solution {
public:
    bool f(vector<int>& candies, int mid, long long children) {

        long long curr = 0;     // no. of children, to "mid" candies can be alloted

        for (auto& ele : candies) {
            curr += (ele / mid);
        }

        return curr >= children ? true : false;
    }
    int maximumCandies(vector<int>& candies, long long k) {

        int lo = 1, hi = candies[0], mid;

        long long sum = 0;
        for (auto& ele : candies) {
            hi = max(ele, hi);
            sum += ele;
        }

        if (sum < k) {      // if we can't give atleast 1 candy to each child
            return 0;
        }

        int ans;
        while (lo <= hi) {          // binary search the max answer in search space
            mid = lo + (hi - lo) / 2;

            if (f(candies, mid, k)) {
                ans = mid;

                lo = mid + 1;           // here we have to maximize the answer
            } else {
                hi = mid - 1;
            }
        }

        return ans;
    }
};