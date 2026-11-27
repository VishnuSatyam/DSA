/*
1. Next Greater Element (NGE)
For every element in an array, find the first element to its right that is strictly greater than it.
- If no greater element exists, return -1.
- Example: [4, 5, 2, 10]
- Answer: [5, 10, 10, -1]


2. Brute Force Approach
- For every element, traverse the elements to its right.
- Find the first greater element.
- If none exists, return -1.
Complexity:
- Time: O(N²)
- Space: O(N) for the answer.

*/

vector<int> nextGreaterElement(vector<int>& arr) {
    int n = arr.size();
    vector<int> ans(n, -1);

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[j] > arr[i]) {
                ans[i] = arr[j];
                break;
            }
        }
    }

    return ans;
}
/*
3. Optimal Approach – Monotonic Stack
This is the important technique.
- Traverse the array from right to left.
- Maintain a stack of potential next greater elements.
- Remove elements from the stack that are smaller than or equal to the current element.
- If the stack is empty, answer is -1.
- Otherwise, stack top is the next greater element.
- Push the current element.
Complexity:
- Time: O(N) amortized.
- Space: O(N).
*/


#include <bits/stdc++.h>
using namespace std;

vector<int> nextGreaterElement(vector<int>& arr) {
    int n = arr.size();
    vector<int> ans(n);
    stack<int> st;

    for (int i = n - 1; i >= 0; i--) {

        // Remove elements that cannot be NGE
        while (!st.empty() && st.top() <= arr[i]) {
            st.pop();
        }

        // Find the next greater element
        if (st.empty()) {
            ans[i] = -1;
        } else {
            ans[i] = st.top();
        }

        // Push current element
        st.push(arr[i]);
    }

    return ans;
}