#include <stdlib.h>

static int cmp(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    qsort(nums, numsSize, sizeof(int), cmp);

    int cap = 16;
    int** ans = (int**)malloc(cap * sizeof(int*));
    *returnColumnSizes = (int*)malloc(cap * sizeof(int));
    *returnSize = 0;

    for (int i = 0; i < numsSize - 2; i++) {
        if (nums[i] > 0) break;                          // smallest is positive, no zero sum possible
        if (i > 0 && nums[i] == nums[i - 1]) continue;   // skip duplicate first element

        int lo = i + 1, hi = numsSize - 1;
        while (lo < hi) {
            long long sum = (long long)nums[i] + nums[lo] + nums[hi];
            if (sum < 0) {
                lo++;
            } else if (sum > 0) {
                hi--;
            } else {
                if (*returnSize == cap) {
                    cap *= 2;
                    ans = (int**)realloc(ans, cap * sizeof(int*));
                    *returnColumnSizes = (int*)realloc(*returnColumnSizes, cap * sizeof(int));
                }
                int* t = (int*)malloc(3 * sizeof(int));
                t[0] = nums[i]; t[1] = nums[lo]; t[2] = nums[hi];
                ans[*returnSize] = t;
                (*returnColumnSizes)[*returnSize] = 3;
                (*returnSize)++;

                lo++; hi--;
                while (lo < hi && nums[lo] == nums[lo - 1]) lo++;   // skip duplicate second
                while (lo < hi && nums[hi] == nums[hi + 1]) hi--;   // skip duplicate third
            }
        }
    }
    return ans;
}
