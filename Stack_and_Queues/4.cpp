/*
1. Intuition
We need to generate all possible subarrays and add the minimum element of each subarray.

Instead of generating subarrays separately, we can use two loops:
- Outer loop: Fix the starting index i.
- Inner loop: Expand the ending index j.
- Keep track of the minimum element while expanding.
*/


int sumSubarrayMins(vector<int>& arr) {
    int n = arr.size();
    int sum = 0;
    int mod = 1e9 + 7;

    for (int i = 0; i < n; i++) {
        int mini = arr[i];

        for (int j = i; j < n; j++) {
            mini = min(mini, arr[j]);

            sum = (sum + mini) % mod;
        }
    }

    return sum;
}
// tc and sc is O(n^2) and O(1) respectively

//optimal approach

/*Optimal approach – Contribution technique + Monotonic Stack
Instead of generating every subarray, let's reverse our thinking.

Rather than asking: What is the minimum of every subarray?

Ask:

For each element, in how many subarrays is this element the minimum?

This is the key observation.

Let's take:

arr = [3, 1, 2, 4]


Consider the element 2.
Contribution of element 2
3 1 2 4
(0 1 2 3)

- Previous Smaller Element (PSE): 1 at index 1.
- Next Smaller Element (NSE): No smaller element, so use array boundary index 4.
  
  How many choices do we have?
- Left choices: \(2-1=1\)
- Right choices: \(4-2=2\)
1 × 2 = 2
Two subarrays have 2 as their minimum: [2] and [2,4].

Therefore, contribution of element 2:
\[
2\times 2=4
\]

Since each of these two subarrays has minimum 2, its total contribution is 4.
4. Deriving the formula
For every element at index \(i\), calculate:
- left: Number of positions between the previous smaller element and current element.
- right: Number of positions between current element and next smaller element.
Then:

Contribution = arr[i] * left * right

And the final answer:

∑arr[i] × left[i] × right[i]

*/
class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {
        int n = arr.size();
        const int mod = 1e9 + 7;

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

        while (!st.empty()) st.pop();   // clear the stack for reuse

        // Next Smaller Element
        for (int i = n - 1; i >= 0; i--) {

            while (!st.empty() && arr[st.top()] > arr[i]) {
                st.pop();
            }

            nse[i] = st.empty() ? n : st.top();

            st.push(i);
        }

        long long sum = 0;

        // Calculate contribution
        for (int i = 0; i < n; i++) {

            long long left = i - pse[i];
            long long right = nse[i] - i;

            long long contribution =
                (arr[i] * left % mod * right) % mod;

            sum = (sum + contribution) % mod;
        }

        return sum;
    }
};

/*Complexity
- Time: \(O(N)\)
- Auxiliary space: \(O(N)\)*/


/*
Let's forget the contribution formula for a moment. We'll understand just these two loops.

We'll use:

```
arr = [3, 2, 1, 4]

Index:  0  1  2  3
Value:  3  2  1  4
```

# **Part 1: Finding PSE (Previous Smaller Element)**

First, understand the logic:

**For every element, we want to find the nearest smaller element on its left.**

For example:

- For `3`, no smaller element exists on its left.
- For `2`, `3` is on the left, but it's bigger. So no PSE.
- For `1`, both `3` and `2` are bigger. So no PSE.
- For `4`, `1` is the nearest smaller element.

### **The code**

```
for (int i = 0; i < n; i++) {

    while (!st.empty() && arr[st.top()] >= arr[i]) {
        st.pop();
    }

    pse[i] = st.empty() ? -1 : st.top();

    st.push(i);
}
```

Let's understand every line.

### **Step 1: i = 0**

Current element = `3`.

Stack is empty.

```
while (!st.empty() && ...)
```

Stack is empty, so condition is false.

Now:

```
pse[i] = st.empty() ? -1 : st.top();
```

Since stack is empty:

```
pse[0] = -1;
```

Then:

```
st.push(i);
```

We push index `0`.

**After i = 0**

PSE = -1

**3**

0

**2**

1

**1**

2

**4**

3

Stack (indices): `[0]`

The stack stores indices, not values. Index 0 represents value 3.

### **Step 2: i = 1**

Current element = `2`.

Stack contains index `0`, whose value is `3`.

Now check:

```
arr[st.top()] >= arr[i]
```

Substitute:

```
arr[0] >= arr[1]

3 >= 2   // TRUE
```

So we execute:

```
st.pop();
```

Why?

Because `3` cannot be the previous smaller element of `2`. It's bigger!

Now the stack becomes empty.

Therefore:

```
pse[1] = -1;
```

Push index `1`.

**After i = 1**

**3**

0

**2**

1

**1**

2

**4**

3

Stack (indices): `[1]`

PSE = -1

### **Step 3: i = 2**

Current element = `1`.

Stack contains index `1`, value `2`.

Check:

```
2 >= 1  // TRUE
```

Pop index `1`.

Stack becomes empty.

Therefore:

```
pse[2] = -1;
```

Push index `2`.

Stack: `[2]`

### **Step 4: i = 3**

Current element = `4`.

Stack contains index `2`, value `1`.

Check:

```
1 >= 4  // FALSE
```

We don't pop anything.

Now:

```
pse[3] = st.top();
```

`st.top()` is index `2`.

So:

```
pse[3] = 2;
```

Push index `3`.

Stack: `[2, 3]`

### **Final PSE**

| Index | Element | PSE index |
| ----- | ------- | --------- |
| 0     | 3       | -1        |
| 1     | 2       | -1        |
| 2     | 1       | -1        |
| 3     | 4       | 2         |

# **PSE = [-1, -1, -1, 2]**

# **Part 2: Finding NSE (Next Smaller Element)**

Now we do the opposite.

**For every element, find the nearest smaller element on its right.**

The important difference:

- PSE: Traverse left to right.
- NSE: Traverse right to left.

### **The code**

```
for (int i = n - 1; i >= 0; i--) {

    while (!st.empty() && arr[st.top()] > arr[i]) {
        st.pop();
    }

    nse[i] = st.empty() ? n : st.top();

    st.push(i);
}
```

Let's dry-run it.

### **Step 1: i = 3**

Current element = `4`.

Stack is empty.

No NSE exists yet.

```
nse[3] = n;  // 4
```

Push index `3`.

Stack: `[3]`

### **Step 2: i = 2**

Current element = `1`.

Stack contains index `3`, value `4`.

Check:

```
arr[3] > arr[2]

4 > 1  // TRUE
```

Pop index `3`.

Stack becomes empty.

Therefore:

```
nse[2] = 4;
```

Push index `2`.

Stack: `[2]`

### **Step 3: i = 1**

Current element = `2`.

Stack contains index `2`, value `1`.

Check:

```
1 > 2  // FALSE
```

Don't pop.

Therefore:

```
nse[1] = 2;
```

Push index `1`.

Stack: `[2, 1]`

### **Step 4: i = 0**

Current element = `3`.

Stack top is index `1`, value `2`.

Check:

```
2 > 3  // FALSE
```

Don't pop.

Therefore:

```
nse[0] = 1;
```

Push index `0`.

Stack: `[2, 1, 0]`

### **Final NSE**

| Index | Element | NSE index |
| ----- | ------- | --------- |
| 0     | 3       | 1         |
| 1     | 2       | 2         |
| 2     | 1       | 4         |
| 3     | 4       | 4         |

# **NSE = [1, 2, 4, 4]**

# **Part 3: The most important thing to understand**

Why are we popping elements?

Because we are eliminating elements that cannot be the nearest smaller element for the current element.

And why do we push `i`?

Because the current element might be the smaller element for some future element.

**Remember these four things:**

| PSE                 | NSE                 |
| ------------------- | ------------------- |
| Left to right       | Right to left       |
| Pop `>=`            | Pop `>`             |
| Empty means `-1`    | Empty means `n`     |
| Store current index | Store current index |


//  > and >= thing: 
This is probably the most important tricky part of LeetCode 907. It is about **handling duplicate elements without counting the same subarray twice.**

Let's understand it using your example:

```
arr = [1, 1, 1]
```

## **1. What happens if we use&#x20;**`>=`**&#x20;in both PSE and NSE?**

Suppose we use `>=` in both loops.

For every element, equal elements will also be popped.

This means:

| Index | Element | PSE | NSE |
| ----- | ------- | --- | --- |
| 0     | 1       | -1  | 3   |
| 1     | 1       | -1  | 3   |
| 2     | 1       | -1  | 3   |

Now calculate contributions:

| Index | Left | Right | Contribution |
| ----- | ---- | ----- | ------------ |
| 0     | 1    | 3     | 3            |
| 1     | 2    | 2     | 4            |
| 2     | 3    | 1     | 3            |

Total:

\\[ 3+4+3=10 \\]

But the correct answer is:

\\[ 1+1+1+1+1+1=6 \\]

**Why did we get 10?** Because some subarrays were counted multiple times.

For example, `[1,1]` has two equal minimum elements. Both elements claim to be the minimum of that same subarray.

We need to prevent this.

## **2. Our solution: Give ownership to one equal element**

We use:

- PSE: `>=`
- NSE: `>`

This means equal elements are treated differently on the two sides.

Let's see the result:

For `arr = [1,1,1]`:

| Index | Element | PSE | NSE | Left | Right |
| ----- | ------- | --- | --- | ---- | ----- |
| 0     | 1       | -1  | 1   | 1    | 1     |
| 1     | 1       | -1  | 2   | 2    | 1     |
| 2     | 1       | -1  | 3   | 3    | 1     |

Contributions:

\\[ 1\times1\times1=1 \\]

\\[ 1\times2\times1=2 \\]

\\[ 1\times3\times1=3 \\]

Total:

\\[ \boxed{1+2+3=6} \\]

Now every subarray is counted exactly once!

## **3. But WHY specifically&#x20;**`>=`**&#x20;and&#x20;**`>`**?**

Let's understand the logic.

**PSE:**

```
while (!st.empty() && arr[st.top()] >= arr[i])
```

We pop equal elements too.

This allows the current element to take responsibility for subarrays containing equal elements on its left.

**NSE:**

```
while (!st.empty() && arr[st.top()] > arr[i])
```

We don't pop equal elements.

This means an equal element on the right acts as a boundary.

Together, these rules assign duplicate-minimum subarrays consistently to the rightmost equal minimum.

## **4. Remember this for interviews**

| Boundary | Condition |
| -------- | --------- |
| PSE      | `>=`      |
| NSE      | `>`       |

The reverse convention is also valid:

| Boundary | Condition |
| -------- | --------- |
| PSE      | `>`       |
| NSE      | `>=`      |

Both work, provided you use opposite strictness for the two boundaries.

*/