/*approach is straightforward:

Stock Span = Current Index − Previous Greater Element Index
1. Understand the intuition
Given:
price = {100, 80, 60, 70, 60, 75, 85};


We need to find the number of consecutive days (including today) where the price was less than or equal to today's price.

The key observation is:

Instead of counting backwards one by one, find the Previous Greater Element (PGE) for every day.
For example, at index 5, price is 75.
- Previous greater element is 100 at index 0.
- Span = 5 − 0 = 5.



*/



vector<int> stockSpan(vector<int>& price) {
    vector<int> ans(price.size(), 0);
    stack<int> s;

    for (int i = 0; i < price.size(); i++) {

        while (!s.empty() && price[s.top()] <= price[i]) {
            s.pop();
        }

        if (s.empty()) {
            ans[i] = i + 1;
        }
        else {
            ans[i] = i - s.top();  // i - prevHigh
        }

        s.push(i);
    }

    return ans;
}

//Time Complexity: O(N)
//Space Complexity: O(N)



/*In LeetCode, we process prices one at a time, so we can maintain the span directly.

We'll store pairs:
stack<pair<int, int>> st;


Each pair contains:
- first = Stock price.
- second = Span calculated for that price.*/