#include <stdlib.h>
#include <string.h>

int* smallerNumbersThanCurrent(int* nums, int numsSize, int* returnSize) {
    int count[101] = {0};
    for (int i = 0; i < numsSize; i++) {
        count[nums[i]]++;
    }
    // prefix sums: count[v] becomes how many elements are <= v
    for (int v = 1; v <= 100; v++) {
        count[v] += count[v - 1];
    }
    int* ans = (int*)malloc(numsSize * sizeof(int));
    for (int i = 0; i < numsSize; i++) {
        ans[i] = nums[i] == 0 ? 0 : count[nums[i] - 1];
    }
    *returnSize = numsSize;
    return ans;
}
