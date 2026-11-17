#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>

typedef int ElemType;

struct ListNode {
	uint32_t idx;
	ElemType el;
};

typedef struct ListNode *List;

bool compare_(uint32_t a, uint32_t b)
{
	return a < b;
}

void straight_insertion_sort(List list, uint32_t size,
			     bool(compare)(uint32_t, uint32_t))
{
	if (!list || size == 0)
		return;
	for (uint32_t i = 1; i < size; ++i) {
		uint32_t swap_i = i;
		// find the swap index
		while (swap_i != 0 &&
		       compare(list[i].idx, list[swap_i - 1].idx)) {
			--swap_i;
		}
		// same part
		if (swap_i != i) {
			struct ListNode temp = list[i];
			memmove(list + swap_i + 1, list + swap_i,
				sizeof(struct ListNode) * (i - swap_i));
			list[swap_i] = temp;
		}
	}
}

void binary_insertion_sort(List list, uint32_t size,
			   bool(compare)(uint32_t, uint32_t))
{
	if (!list || size == 0)
		return;
	for (uint32_t i = 1; i < size; ++i) {
		uint32_t swap_i = i;
		// only this part differ to straight insertion
		// while (list[swap_i-1].idx > list[i].idx) {
		//     if (swap_i-1 == 0) break;
		//     --swap_i;
		// }
		uint32_t left = 0, right = i - 1;
		// binary search, but regard equal node as lower one
		while (left <= right) {
			uint32_t middle = left + (right - left) / 2;
			if (compare(list[i].idx, list[middle].idx))
				if (middle == 0)
					break;
				else
					right = middle - 1;
			else
				left = middle + 1;
		}
		swap_i = left;
		// same as straight insertion sort
		if (swap_i != i) {
			struct ListNode temp = list[i];
			memmove(list + swap_i + 1, list + swap_i,
				sizeof(struct ListNode) * (i - swap_i));
			list[swap_i] = temp;
		}
	}
}

void print_list(List list, uint32_t size)
{
	for (uint32_t i = 0; i < size; ++i) {
		printf("[%u]: %d\n", list[i].idx, list[i].el);
	}
}

// ========================================================
static bool is_sorted(List list, uint32_t size)
{
	for (uint32_t i = 1; i < size; ++i) {
		if (list[i - 1].idx > list[i].idx)
			return false;
	}
	return true;
}

// 检查稳定性：相同 idx 的元素，其 el 顺序应与原数组一致
static bool is_stable(List sorted, List original, uint32_t size)
{
	for (uint32_t i = 0; i < size; ++i) {
		// 在 original 中找到与 sorted[i] 相同 idx 且相同 el 的位置，并检查相对顺序
		// 更简单的做法：对每个 idx 检查 el 子序列是否与原数组一致
	}
	// 简化：用冒泡比较同一 idx 下 el 的出现顺序
	for (uint32_t i = 0; i < size; ++i) {
		for (uint32_t j = i + 1; j < size; ++j) {
			if (sorted[i].idx == sorted[j].idx) {
				// 在 original 中，sorted[i].el 应出现在 sorted[j].el 之前
				uint32_t pos_i = UINT32_MAX, pos_j = UINT32_MAX;
				for (uint32_t k = 0; k < size; ++k) {
					if (original[k].idx == sorted[i].idx &&
					    original[k].el == sorted[i].el &&
					    pos_i == UINT32_MAX)
						pos_i = k;
					if (original[k].idx == sorted[j].idx &&
					    original[k].el == sorted[j].el &&
					    pos_j == UINT32_MAX)
						pos_j = k;
				}
				if (pos_i > pos_j)
					return false;
			}
		}
	}
	return true;
}

void test(void)
{
	// 测试用例：乱序，包含重复 idx
	struct ListNode arr[] = { { 5, 50 }, { 3, 30 }, { 5, 51 }, { 1, 10 },
				  { 4, 40 }, { 3, 31 }, { 2, 20 }, { 1, 11 } };
	uint32_t n = sizeof(arr) / sizeof(arr[0]);

	// 测试直接插入排序
	struct ListNode copy1[n];
	memcpy(copy1, arr, sizeof(arr));
	straight_insertion_sort(copy1, n, compare_);
	printf("Straight insertion sort:\n");
	print_list(copy1, n);
	assert(is_sorted(copy1, n));
	assert(is_stable(copy1, arr, n));

	// 测试二分插入排序
	struct ListNode copy2[n];
	memcpy(copy2, arr, sizeof(arr));
	binary_insertion_sort(copy2, n, compare_);
	printf("Binary insertion sort:\n");
	print_list(copy2, n);
	assert(is_sorted(copy2, n));
	assert(is_stable(copy2, arr, n));

	// 额外边界测试：空数组、单元素、已排序、逆序
	struct ListNode empty[1] = { { 0, 0 } };
	straight_insertion_sort(empty, 0, compare_);
	binary_insertion_sort(empty, 0, compare_);

	struct ListNode single[] = { { 42, 100 } };
	straight_insertion_sort(single, 1, compare_);
	assert(single[0].idx == 42);
	binary_insertion_sort(single, 1, compare_);
	assert(single[0].idx == 42);

	struct ListNode rev[] = { { 3, 3 }, { 2, 2 }, { 1, 1 } };
	straight_insertion_sort(rev, 3, compare_);
	assert(is_sorted(rev, 3));
	struct ListNode rev2[] = { { 3, 3 }, { 2, 2 }, { 1, 1 } };
	binary_insertion_sort(rev2, 3, compare_);
	assert(is_sorted(rev2, 3));

	printf("All tests passed!\n");
}

int main(void)
{
	test();
	return 0;
}
