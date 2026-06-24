#ifndef EX2_REPO_TESTBUSLINES_H
#define EX2_REPO_TESTBUSLINES_H
// write only between #define EX2_REPO_TESTBUSLINES_H and #endif //EX2_REPO_TESTBUSLINES_H
#include "sort_bus_lines.h"

/**
 * Checks if the given array of BusLines is sorted by distance in ascending order.
 * @param start Pointer to the first element of the array.
 * @param end Pointer to the last element of the array.
 * @return 1 if sorted, 0 otherwise.
 */

int is_sorted_by_distance (const BusLine *start, const BusLine *end);

/**
 * Checks if the given array of BusLines is sorted by duration in ascending order.
 * @param start Pointer to the first element of the array.
 * @param end Pointer to the last element of the array.
 * @return 1 if sorted, 0 otherwise.
 */

int is_sorted_by_duration (const BusLine *start, const BusLine *end);

/**
 * Checks if the given array of BusLines is sorted by frequency in ascending order.
 * @param start Pointer to the first element of the array.
 * @param end Pointer to the last element of the array.
 * @return 1 if sorted, 0 otherwise.
 */

int is_sorted_by_frequency (const BusLine *start, const BusLine *end);

/**
 * Checks if the given array of BusLines is sorted by name lexicographically.
 * @param start Pointer to the first element of the array.
 * @param end Pointer to the last element of the array.
 * @return 1 if sorted, 0 otherwise.
 */

int is_sorted_by_name (const BusLine *start, const BusLine *end);

/**
 * TODO add documentation
 */
int is_equal (const BusLine *start_sorted,
              const BusLine *end_sorted,
              const BusLine *start_original,
              const BusLine *end_original);
// write only between #define EX2_REPO_TESTBUSLINES_H and #endif //EX2_REPO_TESTBUSLINES_H
#endif //EX2_REPO_TESTBUSLINES_H
