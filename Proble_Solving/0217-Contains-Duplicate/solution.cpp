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
