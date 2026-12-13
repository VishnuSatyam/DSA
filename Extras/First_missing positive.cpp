// brute force approach 

/*can iterate over positive integers starting from 1 and check whether each integer exists in the array."

For every number from 1 onwards:
- Search the entire array.
- If the number doesn't exist, return it.
Example:

[3, 4, -1, 1]
- Is 1 present? Yes.
- Is 2 present? No.
- Answer = 2.
Complexity:
- Time: \(O(n^2)\)
- Space: \(O(1)\)/
*/

class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = nums.size();

        for (int i = 1; i <= n + 1; i++) {
            bool found = false;

            for (int j = 0; j < n; j++) {
                if (nums[j] == i) {
                    found = true;
                    break;
                }
            }

            if (!found) return i;
        }

        return n + 1;
    }
};







/*Here's the important observation.

Suppose the array has n elements.

What is the maximum possible answer?

Consider:
[1, 2, 3, 4]


The answer is 5.

Now consider:
[1, 2, 3, 4, 5]


The answer is 6.

Therefore:

The answer must always lie between 1 and n + 1.

Why?

Because an array of size n cannot contain all n + 1 positive integers from 1 to n + 1.

This observation is the key to solving the problem.
4. The optimal approach – Cyclic Sort
Here's where the actual logic comes in.

We have an array:
[3, 4, -1, 1]


Imagine we could rearrange it so that:
- Number 1 goes to index 0.
- Number 2 goes to index 1.
- Number 3 goes to index 2.
- Number 4 goes to index 3.
In other words:
\[
\text{Correct index} = \text{Number} - 1
\]

Our target arrangement would be:
[1, 2, 3, 4]


But we don't have to sort the entire array.

We only need to place valid numbers in their correct positions./


The three conditions
For every index i, examine nums[i].

Condition 1: Is the number positive?
nums[i] >= 1


Condition 2: Is the number within the array's valid range?
nums[i] <= n


Condition 3: Is its correct position occupied by a different number?
nums[nums[i] - 1] != nums[i]

If all three conditions hold, swap the current number into its correct position.

Otherwise, move to the next index.

Why condition 3?

Consider:
[1, 1]


If we keep swapping duplicate 1s, we will enter an infinite loop.

The third condition prevents that.*/


class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            while (nums[i] >= 1 && nums[i] <= n &&
                   nums[nums[i] - 1]!= nums[i]) {
                swap(nums[i],nums[nums[i] - 1]);
            }
        }
        for (int i = 0; i < n; i++) {
            if (nums[i] != i + 1) {
                return i + 1;
            }
        }
        return n + 1;
    }
};
