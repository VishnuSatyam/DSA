/*What is the Celebrity Problem?
You are given an n × n matrix M where:

M[i][j] = 1 means person i knows person j.

M[i][j] = 0 means person i does not know person j.

A celebrity is someone who satisfies TWO conditions:
1. Everyone knows the celebrity. (Entire column is 1, except possibly the diagonal.)
2. Celebrity knows nobody. (Entire row is 0, except possibly the diagonal.)


approach: 
we're maintaining two arrays:
vector<int> knowMe(n, 0);
vector<int> Iknow(n, 0);


- knowMe[i] = Number of people who know person i.
- Iknow[i] = Number of people person i knows.
Then you traverse the entire matrix.

for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
        if (i != j && M[i][j] == 1) {
            knowMe[j]++;
            Iknow[i]++;
        }
    }
}


Why these two increments?

Suppose M[i][j] == 1.

It means person i knows person j.

Therefore:
- Person j is known by one more person → knowMe[j]++.
- Person i knows one more person → Iknow[i]++.


How do we identify the celebrity?
Your second loop:
for (int i = 0; i < n; i++) {
    if (knowMe[i] == n-1 && Iknow[i] == 0) {
        return i;
    }
}

return -1;

Remember the two celebrity conditions:
Condition	Meaning
knowMe[i] == n-1	Everyone else knows person i.
Iknow[i] == 0	Person i knows nobody.

If both conditions hold, we found our celebrity.

*/


class Solution {
public:
    int celebrity(vector<vector<int>>& M) {
        int n = M.size();

        vector<int> knowMe(n, 0);
        vector<int> Iknow(n, 0);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i != j && M[i][j] == 1) {
                    knowMe[j]++;
                    Iknow[i]++;
                }
            }
        }

        for (int i = 0; i < n; i++) {
            if (knowMe[i] == n-1 && Iknow[i] == 0) {
                return i;
            }
        }

        return -1;
    }
};

//- TC: O(n²)
// - SC: O(n)



// optimal approach:


/*1. Two-pointer elimination
You initialize:
int top = 0;
int down = n - 1;


Then:
while (top < down) {
    if (M[top][down] == 1) {
        top++;
    }
    else {
        down--;
    }
}


Why does this work?

We compare two people: top and down.

There are only two possibilities:
Case 1: M[top][down] == 1

Person top knows person down.
Eliminate top
- A celebrity knows nobody.
- But top knows down.
- Therefore, top cannot be a celebrity.
- Move top++.

Case 2: M[top][down] == 0

Person top does not know person down.
Eliminate down
- Everyone must know the celebrity.
- But top doesn't know down.
- Therefore, down cannot be a celebrity.
- Move down--.


2. After the while loop
if (top > down) return -1;


Actually, with this algorithm, top and down meet at exactly one index.

That index is our potential celebrity.
int candidate = top;


But remember: potential celebrity doesn't mean confirmed celebrity.

3. Verify the candidate
We need to check two conditions:
for (int i = 0; i < n; i++) {
    if (i == candidate) continue;  // we don't check the candidate against themselves

    if (M[candidate][i] == 1 || M[i][candidate] == 0) {
        return -1;
    }
}

return candidate;


- M[candidate][i] == 1: Candidate knows someone. Invalid.
- M[i][candidate] == 0: Someone doesn't know the candidate. Invalid.
If neither condition occurs, we have found our celebrity.

*/

class Solution {
public:
    int celebrity(vector<vector<int>>& M) {
        int n = M.size();

        int top = 0;
        int down = n - 1;

        while (top < down) {
            if (M[top][down] == 1) {
                top++;
            }
            else {
                down--;
            }
        }


        for (int i = 0; i < n; i++) {
            if (i == top) continue;

            if (M[top][i] == 1 || M[i][top] == 0) {
                return -1;
            }
        }

        return top;
    }
};