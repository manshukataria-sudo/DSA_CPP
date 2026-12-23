#include <iostream>
#include <vector>
#include <stack>
using namespace std;

/** 
 * https://leetcode.com/problems/online-stock-span/
 * TC = O(2 * N)
 * SC = O(N)
 * 
*/

class StockSpanner {
  private:
    stack<pair<int, int>> st;           // pair <price, span>

  public:
    StockSpanner() {}

    int next(int price) {

        int span = 1; // current day included

        while (st.size() && st.top().first <= price) {

            span += st.top().second;
            st.pop();
        }

        st.push({price, span});

        return span;
    }
};

/**
 * Your StockSpanner object will be instantiated and called as such:
 * StockSpanner* obj = new StockSpanner();
 * int param_1 = obj->next(price);
 */