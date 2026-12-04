/*
Trapping Rain Water
----------------------
Given n non-negative integers representing an elevation map where the width of each bar is 1, compute how much water it can trap after raining.

Example 1:

Input: height = [0,1,0,2,1,0,1,3,2,1,2,1]

Output: 6

Explanation: The above elevation map (black section) is represented by array [0,1,0,2,1,0,1,3,2,1,2,1]. In this case, 6 units of rain water (blue section) are being trapped.

Example 2:

Input: height = [4,2,0,3,2,5]

Output: 9

Constraints:

n == height.length
1 <= n <= 2 * 104
0 <= height[i] <= 10^5
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
using namespace std;

// Approach 1: Without stack -> using two arrays to store left max and right max
vector<int> getLeftMax(vector<int> &height, int n)
{
    vector<int> leftMax(n);
    leftMax[0] = height[0];
    for (int i = 1; i < n; i++)
    {
        leftMax[i] = max(leftMax[i - 1], height[i]);
    }
    return leftMax;
}

vector<int> getRightMax(vector<int> &height, int n)
{
    vector<int> rightMax(n);
    rightMax[n - 1] = height[n - 1];
    for (int i = n - 2; i >= 0; i--)
    {
        rightMax[i] = max(rightMax[i + 1], height[i]);
    }
    return rightMax;
}

int trapWithArrays(vector<int> &height)
{
    int n = height.size();
    if (n == 1 || n == 0)
        return 0;
    vector<int> leftMax = getLeftMax(height, n);
    vector<int> rightMax = getRightMax(height, n);
    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        sum += min(leftMax[i], rightMax[i]) - height[i];
    }
    return sum;
}

// Approach 2: Using stack
int trap(vector<int> &height) {
    stack<int> indices;
    int water = 0;

    for (int i = 0; i < height.size(); i++) {
        while (!indices.empty() && height[i] > height[indices.top()]) {
            int bottom = indices.top();
            indices.pop();

            if (indices.empty()) break;

            int width = i - indices.top() - 1;
            int boundedHeight = min(height[i], height[indices.top()]) - height[bottom];
            water += width * boundedHeight;
        }
        indices.push(i);
    }

    return water;
}

int main()
{
    vector<int> height = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    cout << trap(height) << endl; // Output: 6

    vector<int> height2 = {4, 2, 0, 3, 2, 5};
    cout << trap(height2) << endl; // Output: 9
    return 0;
}