/*
Brute force approach
Our first thought might be to generate all subarrays and calculate their maximum and minimum separately.

But we can do better even in brute force.

Observation: When we extend a subarray, we only need to update its current maximum and minimum.

We don't need to traverse the subarray again.
*/
long long subArrayRanges(vector<int>& nums) {

    int n = nums.size();
    long long sum = 0;

    for (int i = 0; i < n; i++) {

        int mini = nums[i];
        int maxi = nums[i];

        for (int j = i+1; j < n; j++) {

            mini = min(mini, nums[j]);
            maxi = max(maxi, nums[j]);

            sum += (maxi - mini);
        }
    }
    return sum;
}

// Time = O(N^2), Auxiliary Space = O(1).

// optimal approach 

// just like sum of subarray minimums, we can use the same approach to find sum of subarray maximums. then subtract the two sums to get the answer.


class Solution {
public:

    long long sumSubarrayMins(vector<int>& arr) {
        int n = arr.size();
        vector<int> pse(n), nse(n);
        stack<int> st;

        // Previous Smaller Element
        for (int i = 0; i < n; i++) {
            while (!st.empty() && arr[st.top()] >= arr[i]) {
                st.pop();
            }

            pse[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        // Next Smaller Element
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && arr[st.top()] > arr[i]) {
                st.pop();
            }

            nse[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        long long sum = 0;

        for (int i = 0; i < n; i++) {
            long long left = i - pse[i];
            long long right = nse[i] - i;

            sum += 1LL * arr[i] * left * right;
        }

        return sum;
    }

    long long sumSubarrayMaxs(vector<int>& arr) {
        int n = arr.size();
        vector<int> pge(n), nge(n);
        stack<int> st;

        // Previous Greater Element
        for (int i = 0; i < n; i++) {
            while (!st.empty() && arr[st.top()] <= arr[i]) {
                st.pop();
            }

            pge[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        // Next Greater Element
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && arr[st.top()] < arr[i]) {
                st.pop();
            }

            nge[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        long long sum = 0;

        for (int i = 0; i < n; i++) {
            long long left = i - pge[i];
            long long right = nge[i] - i;

            sum += 1LL * arr[i] * left * right;
        }

        return sum;
    }

    long long subArrayRanges(vector<int>& nums) {

        long long maxSum = sumSubarrayMaxs(nums);
        long long minSum = sumSubarrayMins(nums);

        return maxSum - minSum;
    }
};


// tc and sc is same as sum of subarray minimums and maximums which is O(n) and O(n) respectively.