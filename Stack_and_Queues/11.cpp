/*Core intuition
Asteroids move in two directions:
- Positive (+) → Moving right.
- Negative (-) → Moving left.
A collision is possible only when a positive asteroid is followed by a negative asteroid.

For example:

[5, 10, -5]
- 5 and 10 move right.
- -5 moves left.
- Therefore, -5 can collide with 10.
But [−5, 10] cannot collide because they are moving away from each other.
2. Understanding your code

Step 1: Positive asteroid
if (arr[i] > 0) {
    st.push_back(arr[i]);
}


Simply push it. It moves right, so it cannot collide with the existing asteroids moving right or left that are behind it.

Step 2: Negative asteroid

This is where the interesting logic starts.

while (!st.empty() && st.back() > 0 &&
       st.back() < abs(arr[i])) {
    st.pop_back();
}


Let's understand all three conditions:
Condition	Why?
!st.empty()	Stack must contain an asteroid.
st.back() > 0	Top asteroid must be moving right.
st.back() < abs(arr[i])	Top asteroid must be smaller than the incoming asteroid.

If all three conditions are true, the top asteroid explodes.

We continue because the incoming negative asteroid might collide with another asteroid behind it.


What happens after the while loop?
This is the most important part.

There are three possible scenarios.

Case 1: Stack is empty or top is negative
if (st.empty() || st.back() < 0) {
    st.push_back(arr[i]);
}


No collision is possible.

Why?
- Empty stack: Nothing to collide with.
- Negative top: Both asteroids are moving left, so they cannot collide.
Push the incoming asteroid.

Case 2: Both asteroids have equal size
else if (st.back() == abs(arr[i])) {
    st.pop_back();
}


Both explode.

Example: [5, -5]

Remove 5 from the stack. The incoming -5 is also destroyed, so we don't push it.

Case 3: Stack top is larger

Do nothing.

Example: [10, -5]

The incoming -5 explodes because 10 is larger.

The existing 10 remains in the stack.

*/

class Solution {
public:
    vector<int> asteroidCollision(vector<int>& asteroids) {
        vector<int> st;

        for (int i = 0; i < asteroids.size(); i++) {
            if (asteroids[i] > 0) {
                st.push_back(asteroids[i]);
            }
            else {
                while (!st.empty() && st.back() > 0 &&
                       st.back() < abs(asteroids[i])) {
                    st.pop_back();
                }

                if (st.empty() || st.back() < 0) {
                    st.push_back(asteroids[i]);
                }
                else if (st.back() == abs(asteroids[i])) {
                    st.pop_back();
                }
            }
        }

        return st;
    }
};