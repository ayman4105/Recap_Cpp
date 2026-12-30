# 217. Contains Duplicate

## Problem Information

- Platform: LeetCode
- Difficulty: Easy
- Language: C++
- Topics: Array, Hash Table, Unordered Set
- Status: Accepted
- Test Cases: 80/80

[Problem Link](https://leetcode.com/problems/contains-duplicate/)

[My Submission](https://leetcode.com/problems/contains-duplicate/submissions/2227791081/)

## Problem Statement

Given an array of integers, return true if any value appears
more than once. Otherwise, return false.

## Examples

| Input | Output |
|---|---|
| [1, 2, 3, 1] | true |
| [1, 2, 3, 4] | false |
| [1, 1, 1] | true |
| [5] | false |

## Constraints

- 1 <= nums.size() <= 100000
- -1000000000 <= nums[i] <= 1000000000

## Approach 1: Brute Force

Compare every element with all subsequent elements.
Return true immediately when a duplicate is found.

### Complexity

- Worst-case Time: O(n^2)
- Auxiliary Space: O(1)

## Approach 2: Unordered Set - My Submitted Approach

An unordered_set stores unique values only.

1. Create an empty unordered_set.
2. Iterate through the vector.
3. Insert each element into the set.
4. Compare the sizes of the vector and the set.
5. Return true if the sizes are different.

### Dry Run

Input: [1, 2, 3, 1]

| Current Element | Set Contents | Set Size |
|---|---|---|
| 1 | {1} | 1 |
| 2 | {1, 2} | 2 |
| 3 | {1, 2, 3} | 3 |
| 1 | {1, 2, 3} | 3 |

The vector contains four elements, while the set contains
three unique elements. Therefore, a duplicate exists.

## Solution

```cpp
#include <vector>
#include <unordered_set>

class Solution {
public:
    bool containsDuplicate(std::vector<int>& nums) {
        std::unordered_set<int> numbers;

        for (int num : nums) {
            numbers.insert(num);
        }

        return nums.size() != numbers.size();
    }
};
```

## Complexity Analysis

- Average Time Complexity: O(n)
- Worst-case Time Complexity: O(n^2)
- Auxiliary Space Complexity: O(n)

Hash table insertion takes constant time on average.
The worst case may occur due to hash collisions.

## Submission Results

| Metric | Result |
|---|---|
| Status | Accepted |
| Test Cases | 80/80 |
| Runtime | 97 ms |
| Runtime Beats | 19.41% |
| Memory | 114.92 MB |
| Memory Beats | 14.57% |

## Common Mistakes

- Confusing an element value with its index in a range-based loop.
- Using <= nums.size() and accessing an out-of-bounds element.
- Using sizeof(nums) instead of nums.size().
- Using the XOR operator (^) as mathematical exponentiation.
- Validating constraints that the problem already guarantees.
- Keeping the set as a class member without clearing it between calls.

## Key Concepts Learned

- Range-based for loops
- std::unordered_set
- Unique element storage
- Hash table operations
- Time and space complexity
- Time-space trade-off

## Possible Optimization

Return immediately after detecting the first duplicate,
instead of inserting all elements before comparing sizes.

This preserves O(n) average time complexity and can reduce
execution time and memory usage when duplicates appear early.

## Interview Questions

### 1. Why does unordered_set help detect duplicates?

Because it stores unique keys only and supports lookup
and insertion in constant time on average.

### 2. Why is the brute-force approach slower?

It may compare every pair of elements, resulting in
O(n^2) worst-case time complexity.

### 3. What is the difference between vector and unordered_set?

A vector preserves element order and allows duplicates.
An unordered_set stores unique keys without guaranteeing order.

### 4. Why do we use extra memory?

We trade additional memory for improved execution time.

### 5. Can the solution be improved further?

Yes. Detect duplicates during insertion and return immediately
when a duplicate is found.

## Final Evaluation

- Problem-solving score: 9/10
- Solution correctness: Accepted
- Optimization: Improved from quadratic to average linear time
