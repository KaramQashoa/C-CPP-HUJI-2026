#include "test_bus_lines.h"
#include <string.h>
#define FALSE 0
#define TRUE 1

int is_sorted_by_distance (const BusLine *start, const BusLine *end) {
    BusLine const *scan_p = start;

    while (scan_p < end) {
        BusLine const *next_scan_p = scan_p + 1;
        if (scan_p->distance > next_scan_p->distance) {
            return FALSE;
        }
        scan_p++;
    }
    return TRUE;
}

int is_sorted_by_duration (const BusLine *start, const BusLine *end) {
    BusLine const *scan_p = start;
    while (scan_p < end) {
        BusLine const *next_scan_p = scan_p + 1;
        if (scan_p->duration > next_scan_p->duration) {
            return FALSE;
        }
        scan_p++;
    }
    return TRUE;
}

int is_sorted_by_frequency (const BusLine *start, const BusLine *end) {
    BusLine const *scan_p = start;
    while (scan_p < end) {
        BusLine const *next_scan_p = scan_p + 1;
        if (scan_p->frequency > next_scan_p->frequency) {
            return FALSE;
        }
        scan_p++;
    }
    return TRUE;
}

int is_sorted_by_name (const BusLine *start, const BusLine *end) {
    BusLine const *scan_p = start;
    for (int i = 0; i < end - start; i++) {
        BusLine const *next_scan_p = scan_p + 1;
        if (strcmp(scan_p->name, next_scan_p->name) > 0) {
            return FALSE;
        }
        ++scan_p;
    }
    return TRUE;
}

int is_equal (const BusLine *start_sorted,const BusLine *end_sorted,
            const BusLine *start_original,const BusLine *end_original) {
    if (end_original - start_original != end_sorted - start_sorted) {
        return FALSE;
    }

    BusLine const *scan_o_p = start_original;
    BusLine const *scan_s_p = start_sorted;
    while (scan_o_p <= end_original) {
        int f = 0;
        while (scan_s_p <= end_sorted) {
            if (strcmp(scan_o_p->name, scan_s_p->name) == 0) {
                f = 1;
                break;
            }
            scan_s_p++;
        }
        if (f == 0) {
            return FALSE;
        }
        scan_s_p = start_sorted;
        scan_o_p++;
    }
    return TRUE;
}


