#ifndef EX2_REPO_SORTBUSLINES_H
#define EX2_REPO_SORTBUSLINES_H

// write only between #define EX2_REPO_SORTBUSLINES_H and #endif //EX2_REPO_SORTBUSLINES_H
#include <string.h>

#define NAME_LEN 21
/**
 * TODO add documentation
 */
typedef struct BusLine
{
    char name[NAME_LEN];
    int distance, duration, frequency;
} BusLine;

typedef enum SortType
{
    DISTANCE,
    DURATION,
    FREQUENCY
} SortType;

/**
 * Sorts the bus lines by their name in ascending order using Bubble Sort algorithm.
 * @param start Pointer to the first BusLine in the array.
 * @param end Pointer to the last BusLine in the array.
 */

void bus_bubble_sort (BusLine *start, BusLine *end);

/**
 * Sorts the bus lines according to the given sort type using Quick Sort algorithm.
 * @param start Pointer to the first BusLine in the sub-array.
 * @param end Pointer to the last BusLine in the sub-array.
 * @param sort_type The criteria for sorting (DISTANCE, DURATION, or FREQUENCY).
 */

void bus_quick_sort (BusLine *start, BusLine *end, SortType sort_type);

/**
 * Partitions the bus lines array around a pivot (the last element).
 * @param start Pointer to the first BusLine in the sub-array.
 * @param end Pointer to the last BusLine in the sub-array (the pivot).
 * @param sort_type The criteria for comparison.
 * @return A pointer to the pivot's final position after partitioning.
 */

BusLine *partition (BusLine *start, BusLine *end, SortType sort_type);

// write only between #define EX2_REPO_SORTBUSLINES_H and #endif //EX2_REPO_SORTBUSLINES_H
#endif //EX2_REPO_SORTBUSLINES_H
