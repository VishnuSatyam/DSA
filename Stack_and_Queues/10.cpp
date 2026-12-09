/*We maintain a stack of pairs:
stack<pair<int,int>> st;


Each pair stores:
{value, minimum_so_far}


For example, if we push 5, we store {5,5}.

If we push 3, we store {3,3}.

If we push 7, we store {7,3}.

Why? Because 3 is still the minimum element in the stack.
*/
class MinStack {
public:
    stack<pair<int,int>> st;

    MinStack() {}

    void push(int val) {
        if (st.empty()) {
            st.push({val, val});
        }
        else {
            st.push({val, min(val, st.top().second)});
        }
    }

    void pop() {
        st.pop();
    }

    int top() {
        return st.top().first;
    }

    int getMin() {
        return st.top().second;
    }
};

/*- TC: O(1) per operation.
- SC: O(2n) auxiliary space.*/


// optimal approach: use 1 stack and a variable to store the minimum value.

/*optimized approach reduces the auxiliary space overhead by avoiding the storage of a minimum alongside every element.

Our previous approach stores:
stack<pair<int, int>> st;


That means every element stores two integers:
1. Actual value.
2. Minimum so far.

Instead, we can store only one value per element using mathematical encoding.
1. Optimized approach: Mathematical encoding
Maintain:
- A normal stack of integers.
- A variable mini that stores the current minimum.
The trick is to encode a value whenever we push a new minimum.

When pushing:

If value >= mini, push the value normally.

If value < mini, push:

encoded = 2 * value - mini


Then update:

mini = value


When popping:
If the popped value >= mini, pop normally.
If the popped value < mini, it means we are popping an encoded value.
In this case, we need to update mini:
mini = 2 * mini - popped_value

*/
class MinStack {
private:
    stack<long long> st;
    long long mini;

public:
    MinStack() {
        mini = LLONG_MAX;
    }

    void push(int value) {
        if (st.empty()) {
            mini = value;
            st.push(value);
        }
        else if (value >= mini) {
            st.push(value);
        }
        else {
            st.push(2LL * value - mini);
            mini = value;
        }
    }

    void pop() {
        if (st.top() < mini) {
            mini = 2 * mini - st.top();
        }

        st.pop();
    }

    int top() {
        if (st.top() < mini) {
            return mini;
        }

        return st.top();
    }

    int getMin() {
        return mini;
    }
};

// tc and sc will be O(1) and O(n) respectively.