#include "sort_bus_lines.h"
#include "test_bus_lines.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TEST_ARGS 2
#define NUM_LINE 60
#define MAX_DIST 1000
#define MIN_DIST 0
#define MAX_FREQ 50
#define MIN_FREQ 1
#define MAX_DUR 100
#define MIN_DUR 10

#define FALSE 0
#define TRUE 1

int valid_buss(int num_of_lines, BusLine *array_lines);
int check_tests(int num_of_lines,BusLine *array_lines);
void check_tests_2(int num_of_lines,BusLine *curr_arr, const BusLine *curr_arr_tes);
void execute_sort(char *command, BusLine *start, BusLine *end);


int main (int argc, char *argv[]) {
    if (argc != TEST_ARGS || (strcmp(argv[1], "by_duration") != 0 && strcmp(argv[1], "by_distance") != 0
        && strcmp(argv[1], "by_frequency") != 0 && strcmp(argv[1], "by_name") != 0 && strcmp(argv[1], "test") != 0)) {
        fprintf(stdout, "Usage: sort_bus_lines <by_duration|by_distance|by_frequency|by_name|test>\n");
        return EXIT_FAILURE;
    }

    int num_of_lines = 0;
    int valid_lines = 0;
    while (valid_lines == 0) {
        char num_Buffer[NUM_LINE];
        fprintf(stdout, "Enter number of lines. Then enter\n");
        if (fgets(num_Buffer, NUM_LINE, stdin) == NULL) {
            return EXIT_FAILURE;
        }

        if (sscanf(num_Buffer, "%d", &num_of_lines) != 1 || num_of_lines <= 0) {
            fprintf(stdout, "Error: number of lines must be greater than 0\n");
        } else {
            valid_lines = 1;
        }
    }

    BusLine *array_lines = malloc(num_of_lines * sizeof(BusLine));
    if (array_lines == NULL) {
        return EXIT_FAILURE;
    } if (valid_buss(num_of_lines, array_lines) == 0) {
        free(array_lines);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "test") == 0) {
        int test_result = check_tests(num_of_lines, array_lines);
        if (test_result == 1) {
            return EXIT_FAILURE;
        }
        free(array_lines);
        return EXIT_SUCCESS;
    }
    BusLine *end_array_lines = array_lines + (num_of_lines - 1);
    execute_sort(argv[1], array_lines, end_array_lines);

    BusLine *curr = array_lines;
    for (int i = 0; i < num_of_lines; i++) {
        fprintf(stdout, "%s,%d,%d,%d\n",(curr + i)->name,(curr + i)->distance,
            (curr + i)->duration,(curr + i)->frequency);
    }
    free(array_lines);
    return EXIT_SUCCESS;
}

void execute_sort(char *command, BusLine *start, BusLine *end) {
    if (strcmp(command, "by_duration") == 0) {
        bus_quick_sort(start, end, DURATION);
    } else if (strcmp(command, "by_distance") == 0) {
        bus_quick_sort(start, end, DISTANCE);
    } else if (strcmp(command, "by_frequency") == 0) {
        bus_quick_sort(start, end, FREQUENCY);
    } else if (strcmp(command, "by_name") == 0) {
        bus_bubble_sort(start, end);
    }
}

int check_tests(int num_of_lines,BusLine *array_lines) {
    BusLine *array_lines_test = malloc(num_of_lines * sizeof(BusLine));
    if (array_lines_test == NULL) {
        free(array_lines);
        return TRUE;
    }

    BusLine *curr_arr = array_lines;
    BusLine *curr_arr_tes = array_lines_test;
    for (int i = 0; i < num_of_lines; i++) {
        *(curr_arr_tes + i) = *(curr_arr + i);
    }

    bus_quick_sort(curr_arr, curr_arr + (num_of_lines - 1), DISTANCE);
    if (is_sorted_by_distance(curr_arr, curr_arr + (num_of_lines - 1))) {
        fprintf(stdout, "TEST 1 PASSED: Array is sorted by distance\n");
    } else {
        fprintf(stdout, "TEST 1 FAILED: Not sorted by distance\n");
    }

    if (is_equal(curr_arr, curr_arr + (num_of_lines - 1),
        curr_arr_tes, curr_arr_tes + (num_of_lines - 1))) {
        fprintf(stdout, "TEST 2 PASSED: Array elements are equal to original\n");
    } else {
        fprintf(stdout, "TEST 2 FAILED: Array elements are not equal to original\n");
    }

    bus_quick_sort(curr_arr, curr_arr + (num_of_lines - 1), DURATION);
    if (is_sorted_by_duration(curr_arr, curr_arr + (num_of_lines - 1))) {
        fprintf(stdout, "TEST 3 PASSED: Array is sorted by duration\n");
    } else {
        fprintf(stdout, "TEST 3 FAILED: Not sorted by duration\n");
    }

    if (is_equal(curr_arr, curr_arr + (num_of_lines - 1),
    curr_arr_tes, curr_arr_tes + (num_of_lines - 1))) {
        fprintf(stdout, "TEST 4 PASSED: Array elements are equal to original\n");
    } else {
        fprintf(stdout, "TEST 4 FAILED: Array elements are not equal to original\n");
    }

    check_tests_2(num_of_lines , curr_arr, curr_arr_tes);

    free(array_lines_test);
    return FALSE;
}

void check_tests_2(int num_of_lines,BusLine *curr_arr, const BusLine *curr_arr_tes) {

    bus_quick_sort(curr_arr, curr_arr + (num_of_lines - 1), FREQUENCY);
    if (is_sorted_by_frequency(curr_arr, curr_arr + (num_of_lines - 1))) {
        fprintf(stdout, "TEST 5 PASSED: Array is sorted by frequency\n");
    } else {
        fprintf(stdout, "TEST 5 FAILED: Not sorted by frequency\n");
    }

    if (is_equal(curr_arr, curr_arr + (num_of_lines - 1),
    curr_arr_tes, curr_arr_tes + (num_of_lines - 1))) {
        fprintf(stdout, "TEST 6 PASSED: Array elements are equal to original\n");
    } else {
        fprintf(stdout, "TEST 6 FAILED: Array elements are not equal to original\n");
    }

    bus_bubble_sort(curr_arr, curr_arr + (num_of_lines - 1));
    if (is_sorted_by_name(curr_arr, curr_arr + (num_of_lines - 1))) {
        fprintf(stdout, "TEST 7 PASSED: Array is sorted by name\n");
    } else {
        fprintf(stdout, "TEST 7 FAILED: Not sorted by name\n");
    }

    if (is_equal(curr_arr, curr_arr + (num_of_lines - 1),
    curr_arr_tes, curr_arr_tes + (num_of_lines - 1))) {
        fprintf(stdout, "TEST 8 PASSED: Array elements are equal to original\n");
    } else {
        fprintf(stdout, "TEST 8 FAILED: Array elements are equal to original\n");
    }
}

int valid_buss(int num_of_lines, BusLine *array_lines) {
    int valid_count = 0;
    while (valid_count < num_of_lines) {
        fprintf(stdout, "Enter line info. Then enter\n");

        char buss_buffer[NUM_LINE];
        if (fgets(buss_buffer, NUM_LINE, stdin) == NULL) {
            return FALSE;
        }

        char temp_name[NAME_LEN];
        int temp_dist, temp_dur, temp_freq;
        int res = sscanf(buss_buffer, "%20[^,],%d,%d,%d", temp_name, &temp_dist, &temp_dur, &temp_freq);

        int f = 1;
        if (res != 4) {
            f = 0;
            fprintf(stdout, "Error: input must contain 4 fields separated by commas without spaces\n");
        } else {
            for (int i = 0; temp_name[i] != '\0'; i++) {
                if (!islower(temp_name[i]) && !isdigit(temp_name[i]) && f == 1) {
                    fprintf(stdout, "Error: bus name should contain only digits and small chars\n");
                    f = 0;
                }
            }

            if ((MIN_DIST > temp_dist || temp_dist > MAX_DIST) && f == 1) {
                fprintf(stdout, "Error: distance should be an integer between 0 and 1000 (includes)\n");
                f = 0;
            }
            else if ((MIN_DUR > temp_dur || temp_dur > MAX_DUR) && f == 1) {
                fprintf(stdout, "Error: duration should be an integer between 10 and 100 (includes)\n");
                f = 0;
            }
            else if ((MIN_FREQ > temp_freq || temp_freq > MAX_FREQ) && f == 1) {
                fprintf(stdout, "Error: frequency should be an integer between 1 and 50 (includes)\n");
                f = 0;
            }
        }

        if (f == 1) {
            strcpy(array_lines[valid_count].name, temp_name);
            array_lines[valid_count].distance = temp_dist;
            array_lines[valid_count].frequency = temp_freq;
            array_lines[valid_count].duration = temp_dur;
            valid_count++;
        }
    }
    return TRUE;
}