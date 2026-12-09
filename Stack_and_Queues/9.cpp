/*The key intuition: Convert every row into a histogram
Remember LeetCode 84?

We calculated the largest rectangle in a histogram using NSE and PSE.

Now imagine processing the matrix row by row.

For every column:
- If the current cell is 1, increase its height by 1.
- If the current cell is 0, reset its height to 0.
These heights represent consecutive 1s ending at the current row.
Let's build the histograms




Original matrix
	C0	C1	C2	C3	C4
R0	1	0	1	0	0
R1	1	0	1	1	1
R2	1	1	1	1	1
R3	1	0	0	1	0


After row 0
[1, 0, 1, 0, 0]
After row 1
[2, 0, 2, 1, 1]
After row 2
[3, 1, 3, 2, 2]
After row 3
[4, 0, 0, 3, 0]

Notice what happens:

For row 2, our histogram is:
heights = {3, 1, 3, 2, 2};

Now what do we do?

Exactly what we did in LeetCode 84!

Calculate the largest rectangle in this histogram.

Repeat for every row and maintain the global maximum.


Algorithm
1. Initialize a height array of size n with zeros.
2. Traverse every row.
3. Update the heights based on whether the current cell is 1 or 0.
4. Calculate the largest rectangle in the current histogram using your LeetCode 84 solution.
5. Update the maximum area.
*/


class Solution {
public:

    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size();

        vector<int> nse(n), pse(n);
        stack<int> st;

        // PSE
        for (int i = 0; i < n; i++) {
            while (!st.empty() && heights[st.top()] >= heights[i]) {
                st.pop();
            }

            pse[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        // NSE
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && heights[st.top()] >= heights[i]) {
                st.pop();
            }

            nse[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        int maxi = 0;

        for (int i = 0; i < n; i++) {
            int width = nse[i] - pse[i] - 1;
            maxi = max(maxi, heights[i] * width);
        }

        return maxi;
    }

    int maximalRectangle(vector<vector<char>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();

        vector<int> heights(n, 0);

        int maxi = 0;

        for (int i = 0; i < m; i++) {

            for (int j = 0; j < n; j++) {

                if (matrix[i][j] == '1') {
                    heights[j]++;
                }
                else {
                    heights[j] = 0;
                }
            }

            maxi = max(maxi, largestRectangleArea(heights));
        }

        return maxi;
    }
};