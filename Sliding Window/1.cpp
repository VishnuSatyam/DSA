/*Intuition – Sliding Window
We maintain two pointers:
- left: Starting index of our window.
- right: Ending index of our window.
We also maintain a hashmap to track the last seen index of every character.

The idea:
1. Expand the window by moving right.
2. Check whether the current character has appeared before.
3. If it has appeared inside our current window, move left past its previous occurrence.
4. Update the character's last seen index.
5. Calculate the maximum window length.

*/

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_map<char, int> mp;
        int left = 0, maxi = 0;

        for (int right = 0; right < s.size(); right++) {
            if (mp.find(s[right]) != mp.end()) {
                left = max(left, mp[s[right]] + 1);
            }

            mp[s[right]] = right;

            maxi = max(maxi, right - left + 1);
        }

        return maxi;
    }
};
