//brute force


class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> ans;

        for (int i = 0; i <= n - k; i++) {
            int maxi = nums[i];

            for (int j = i; j < i + k; j++) {
                maxi = max(maxi, nums[j]);
            }

            ans.push_back(maxi);
        }

        return ans;
    }
};

// tc and sc will be O(n-k)*k and O(n-k) respectively.



/*
PROBLEM: Sliding Window Maximum (LeetCode 239)

APPROACH: Monotonic Deque (Decreasing)

1. BRUTE FORCE:
   - For every window of size k, traverse all k elements
     and find the maximum.
   - Time: O(N*K)
   - Bottleneck: Repeatedly checking elements that were
     already considered in previous windows.

2. KEY INTUITION:
   - We need the maximum element in every window of size k.
   - Instead of checking all elements in every window,
     maintain a deque containing only useful candidates
     for the maximum.
   - Use a MONOTONIC DECREASING DEQUE.

   WHY DECREASING?
   - The front of the deque always contains the maximum.
   - If a new element is greater than elements at the back,
     those smaller elements can never become the maximum
     while the new element is present in the window.
   - Hence, remove smaller elements from the back.

3. WHY STORE INDICES INSTEAD OF VALUES?
   - We need to identify when an element goes outside
     the current window.
   - Indices help us check whether an element has expired.
   - Actual value can be accessed using nums[dq.front()]
     or nums[dq.back()].
   - pop_front()/pop_back() remove indices from deque,
     NOT elements from the original array.

4. FOUR STEPS FOR EVERY INDEX i:

   STEP 1: REMOVE EXPIRED INDICES FROM FRONT
   - Current window starts at index (i-k+1).
   - Any index <= i-k is outside the window.
   - Remove it from the front.

   STEP 2: MAINTAIN DECREASING ORDER
   - Compare current value nums[i] with the value at
     the back: nums[dq.back()].
   - While nums[dq.back()] <= nums[i], pop from back.
   - WHY?
     Current element is greater and occurs later.
     Therefore, the smaller element can never be useful
     as a maximum while the current element is present.

   STEP 3: INSERT CURRENT INDEX
   - Push i into the back of the deque.

   STEP 4: STORE THE MAXIMUM
   - A window is complete when i >= k-1.
   - Push nums[dq.front()] into the answer.
   - The front contains the maximum of the current window.

5. IMPORTANT DOUBTS / CONCEPTS:

   Q1. If we pop elements, how do we know the window
       is complete?
   Ans: Window completion depends on the array index i,
        NOT the size of deque.
        i >= k-1 means we have processed at least k elements.

   Q2. Why can deque contain fewer than k elements?
   Ans: It stores only useful maximum candidates,
        not every element in the window.

   Q3. Why remove from front?
   Ans: To remove indices that have gone outside the window.

   Q4. Why remove from back?
   Ans: To remove smaller elements that are dominated
        by the current greater element.

   Q5. How do we access values if deque stores indices?
   Ans: nums[dq.front()] or nums[dq.back()].

6. DRY RUN:
   nums = [1, 3, -1, -3, 5, 3, 6, 7]
   k = 3

   Window          Deque (values)     Maximum
   [1, 3, -1]       [3, -1]             3
   [3, -1, -3]      [3, -1, -3]         3
   [-1, -3, 5]      [5]                 5
   [-3, 5, 3]       [5, 3]              5
   [5, 3, 6]        [6]                 6
   [3, 6, 7]        [7]                 7

   Output = [3, 3, 5, 5, 6, 7]

7. WHY O(N)?
   - Every index is inserted into deque exactly once.
   - Every index is removed at most once.
   - Even though there is a while loop inside the for loop,
     total deque operations across the entire array are O(N).

   Time Complexity: O(N)
   Auxiliary Space: O(K)
   Output Space: O(N-K+1)

8. REVISION TRIGGER:
   - Sliding window + maximum/minimum queries?
   - Think of Monotonic Deque.
   - Front = answer.
   - Front removal = expired index.
   - Back removal = smaller/dominated element.
   - Store indices to track window boundaries.
*/

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        deque<int> dq;
        vector<int> ans;

        for (int i = 0; i < nums.size(); i++) {

            // Remove indices outside current window
            if (!dq.empty() && dq.front() <= i - k)
                dq.pop_front();

            // Maintain decreasing order
            while (!dq.empty() && nums[dq.back()] <= nums[i])
                dq.pop_back();

            // Insert current index
            dq.push_back(i);

            // Window complete: get maximum from front
            if (i >= k - 1)
                ans.push_back(nums[dq.front()]);
        }

        return ans;
    }
};


//Time: \(O(N)\) — each index is inserted and removed at most once.
//Space: \(O(K)\) — deque stores at most K indices (excluding output).
