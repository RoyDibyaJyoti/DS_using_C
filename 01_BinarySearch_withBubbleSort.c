#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* --------------------------------------------------
 * Optimized Bubble Sort
 * Best   : O(n)
 * Avg    : O(n^2)
 * Worst  : O(n^2)
 * Space  : O(1)
 *
 * Optimization:
 *  - Stops early if already sorted
 *  - Tracks last swap position to reduce comparisons
 * -------------------------------------------------- */
static void bubbleSort(int *arr, size_t n) {
    if (!arr || n < 2)
        return;

    size_t new_n;

    do {
        new_n = 0;

        for (size_t i = 1; i < n; ++i) {
            if (arr[i - 1] > arr[i]) {
                int temp = arr[i];
                arr[i] = arr[i - 1];
                arr[i - 1] = temp;
                new_n = i;
            }
        }

        n = new_n;  /* Reduce next pass range */

    } while (new_n > 0);
}

/* --------------------------------------------------
 * Iterative Binary Search
 * Returns index if found, n if not found
 * Time  : O(log n)
 * Space : O(1)
 *
 * Uses half-open interval [low, high)
 * -------------------------------------------------- */
static size_t binarySearch(const int *arr, size_t n, int key) {
    size_t low = 0;
    size_t high = n;

    while (low < high) {
        size_t mid = low + (high - low) / 2;

        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid;
    }

    return n;  /* Not found */
}

int main(void) {
    size_t n;

    printf("Enter number of elements: ");
    if (scanf("%zu", &n) != 1 || n == 0) {
        fprintf(stderr, "Invalid size.\n");
        return EXIT_FAILURE;
    }

    /* Dynamic allocation (portable, safe) */
    int *arr = malloc(n * sizeof *arr);
    if (!arr) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    printf("Enter %zu integers:\n", n);
    for (size_t i = 0; i < n; ++i) {
        if (scanf("%d", &arr[i]) != 1) {
            fprintf(stderr, "Invalid input.\n");
            free(arr);
            return EXIT_FAILURE;
        }
    }

    bubbleSort(arr, n);

    printf("\nSorted array:\n");
    for (size_t i = 0; i < n; ++i)
        printf("%d ", arr[i]);
    printf("\n");

    int key;
    printf("\nEnter element to search: ");
    if (scanf("%d", &key) != 1) {
        fprintf(stderr, "Invalid input.\n");
        free(arr);
        return EXIT_FAILURE;
    }

    size_t index = binarySearch(arr, n, key);

    if (index != n)
        printf("Element found at position %zu\n", index + 1);
    else
        printf("Element not found\n");

    free(arr);
    return EXIT_SUCCESS;
}
