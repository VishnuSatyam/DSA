/*
The key idea is:

For every bar, assume that bar is the smallest height of the rectangle. Find how far the rectangle can extend on both sides without encountering a smaller bar.
1. Formula

Width[i] = NSE[i] - PSE[i] - 1


Area[i] = Height[i] * Width[i]


Therefore:
MaxArea = max(Height[i] * (NSE[i]-PSE[i]-1))


2. What are NSE and PSE?
- NSE[i]: Index of the nearest smaller element on the right.
- PSE[i]: Index of the nearest smaller element on the left.
If no smaller element exists:
- NSE = n
- PSE = -1
*/

class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size();

        vector<int> nse(n), pse(n);
        stack<int> st;

        // Previous Smaller Element (PSE)
        for (int i = 0; i < n; i++) {
            while (!st.empty() && heights[st.top()] >= heights[i]) {
                st.pop();
            }

            pse[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        // Next Smaller Element (NSE)
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && heights[st.top()] >= heights[i]) {
                st.pop();
            }

            nse[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        // Calculate maximum area
        int maxi = 0;

        for (int i = 0; i < n; i++) {
            int width = nse[i] - pse[i] - 1;
            int area = heights[i] * width;

            maxi = max(maxi, area);
        }

        return maxi;
    }
};

//tc and sc will be O(5n) and O(4n) respectively.

