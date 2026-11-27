/*
Edge case       	   What to do
k == n	               Return "0"
Leading zeros	       Remove them
k > 0 after traversal  Remove remaining digits from the back
Result becomes empty   Return "0"
*/


/*
# **LeetCode 402 – Remove K Digits**

## **Optimal Approach: Greedy + Monotonic Stack**

This problem is a perfect application of the monotonic stack pattern.

Let's derive the intuition first.

### **1. Greedy observation**

Our objective is to make the number as small as possible by removing exactly `k` digits.

Consider:

```
num = "1432219"
k = 3
```

Look at two adjacent digits:

```
4 3
```

If we remove `4`, we get a smaller number because `3` comes into its position.

**Greedy rule:**

Whenever the previous digit is greater than the current digit, remove the previous digit.

Why?

Because a smaller digit placed earlier in a number gives us a smaller overall number.

For example:

```
143...
 ^
Remove 4 when we encounter 3
```

We continue this process until:

- The previous digit is smaller than or equal to the current digit, or
- We have removed all `k` digits.

### **2. Why monotonic stack?**

We need to efficiently access the previously selected digit and remove it when necessary.

A stack is perfect because we only need to modify the most recently selected digit.

We maintain a **monotonically increasing stack**.

That means digits in our stack should be in non-decreasing order.

For every new digit:

```
while (!st.empty() && st.back() > digit && k > 0) {
    st.pop_back();
    k--;
}
```

Then push the current digit.

Notice:

- `st.back()` gives the last selected digit.
- If it is greater than the current digit, remove it.
- Continue until the increasing order is restored or `k` becomes zero.

### **3. Complete dry run**

Input:

```
num = "1432219"
k = 3
```

## **Stack visualization**

We process digits from left to right.

**Step 1: Process&#x20;**`{step.d}`

k = 3

**1**

Stack (bottom → top)

Stack is empty. Push 1.

**Step 2: Process&#x20;**`{step.d}`

k = 3

**1, 4**

Stack (bottom → top)

4 > 1 is false. Push 4.

**Step 3: Process&#x20;**`{step.d}`

k = 2

**1, 3**

Stack (bottom → top)

4 > 3. Remove 4, then push 3.

**Step 4: Process&#x20;**`{step.d}`

k = 1

**1, 2**

Stack (bottom → top)

3 > 2. Remove 3, then push 2.

**Step 5: Process&#x20;**`{step.d}`

k = 1

**1, 2, 2**

Stack (bottom → top)

2 > 2 is false. Equal digits are allowed. Push 2.

**Step 6: Process&#x20;**`{step.d}`

k = 0

**1, 2, 1**

Stack (bottom → top)

2 > 1. Remove 2, then push 1.

**Step 7: Process&#x20;**`{step.d}`

k = 0

**1, 2, 1, 9**

Stack (bottom → top)

No removals left. Push 9.

# **Final stack: 1219**

Notice something important: When we encounter the last `1`, we remove `2` because `2 > 1`.

We have now removed exactly three digits: `4`, `3`, and one `2`.

### **4. What if k is still greater than zero?**

Consider:

```
num = "123456"
k = 3
```

The number is already increasing.

Our stack never pops anything.

After processing:

```
Stack = 123456
k = 3
```

We still need to remove three digits.

So remove from the back:

```
while (k > 0) {
    st.pop_back();
    k--;
}
```

Result:

```
123
```

```
*/
class Solution {
public:
    string removeKdigits(string num, int k) {

        string st;

        for (int i = 0; i < num.size(); i++) {

            while (!st.empty() && st.back() > num[i] && k > 0) {
                st.pop_back();
                k--;
            }

            st.push_back(num[i]);
        }

        // Remove remaining digits from the back
        while (!st.empty() && k > 0) {
            st.pop_back();
            k--;
        }

        // Remove leading zeros
        int i = 0;

        while (i < st.size() && st[i] == '0') {
            i++;
        }

        st = st.substr(i);

        return st.empty() ? "0" : st;
    }
};

```
/*What does st.substr(i) do?
This is a C++ string function.

substr(i) means:

Give me a new string starting from index i until the end.

Example:
st = "00123";
i = 2;

st = st.substr(i);


Result:
st = "123";*/


/*
### **6. Complexity analysis**

| Complexity | Value      | Reason                                       |
| ---------- | ---------- | -------------------------------------------- |
| Time       | \\(O(N)\\) | Each digit is pushed and popped at most once |
| Space      | \\(O(N)\\) | Stack can store up to N digits               |

### **7. Interview revision notes**

Remember these four things:

1. Maintain a monotonically increasing stack.
2. If `st.back() > num[i]`, remove the previous digit while `k > 0`.
3. If `k` remains after traversal, remove digits from the back.
4. Remove leading zeros and return `"0"` if the result is empty.

**One important distinction from L9:** In Sum of Subarray Minimums, we used a stack to find boundaries. Here, we use a stack to make greedy removal decisions.

Both use monotonic stacks, but their purposes are different.

Next, you should try explaining why we use `>` and not `>=` in the removal condition.
*/