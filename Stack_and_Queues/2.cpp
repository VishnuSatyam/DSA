/*visualizes the circular array by duplicating it.

Original array:
arr = [2, 10, 12, 1, 11]


Visual representation:
arr = [2, 10, 12, 1, 11, 2, 10, 12, 1, 11]

Why duplicate it?

Because a circular array allows us to continue searching from the beginning after reaching the end.

But we don't actually need to create a duplicate array in our code!

Outer loop:
for (int i = 0; i < n; i++)


We calculate the Next Greater Element for every original array element.

Inner loop:
for (int j = i + 1; j < i + n; j++)


We search the next n-1 elements, including elements that wrap around to the beginning.

int idx = j % n;


This converts the extended index into a valid original array index.

*/

// tc is O(n^2) and sc is O(n) for the answer.

class Solution {
public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = nums.size();
        vector<int> nge(n, -1);

        for (int i = 0; i < n; i++) {

            for (int j = i + 1; j < i + n; j++) {

                int idx = j % n;

                if (nums[idx] > nums[i]) {
                    nge[i] = nums[idx];
                    break;
                }
            }
        }

        return nge;
    }
};


//optimal approach using monotinic stack


class Solution {
public:
    vector<int> nextGreaterElements(vector<int>& arr) {
        int n = arr.size();

        vector<int> nge(n);
        stack<int> st;

        for (int i = 2 * n - 1; i >= 0; i--) {

            while (!st.empty() && st.top() <= arr[i % n]) {
                st.pop();
            }

            if (i < n) {
                nge[i] = st.empty() ? -1 : st.top();
            }

            st.push(arr[i % n]);
        }

        return nge;
    }
};


// this is similar to the previous problem, but here we are using a circular array. The optimal approach is to use a monotonic stack, which allows us to find the next greater element in O(4n) time complexity and O(n) space complexity.



/*Why 2*n - 1?

Because we want to simulate a circular array.

For example:
arr = [2, 10, 12, 1, 11]


We conceptually traverse:
2, 10, 12, 1, 11, 2, 10, 12, 1, 11


We don't actually duplicate the array.*/