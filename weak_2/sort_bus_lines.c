#include "sort_bus_lines.h"
#include <string.h>


void swap(BusLine *a, BusLine *b) {
    BusLine temp = *a;
    *a = *b;
    *b = temp;
}

void bus_bubble_sort (BusLine *start, BusLine *end) {
    if (start >= end){
        return;
    }

    BusLine *cur_p = start;
    for (int i = 0; i < end - start; i++){
        while (cur_p != end - i){
            BusLine *next_cur_p = cur_p + 1;
            if(strcmp(cur_p-> name, next_cur_p -> name) > 0){
                swap(cur_p, next_cur_p);
            }
            ++cur_p;
        }
        cur_p = start;
    }
}

void bus_quick_sort (BusLine *start, BusLine *end, SortType sort_type) {
    if (start >= end) {
        return;
    }

    BusLine *mid = partition(start, end, sort_type);

    if (mid > start) {
        bus_quick_sort(start, mid - 1, sort_type);
    }
    if (mid < end) {
        bus_quick_sort(mid + 1, end, sort_type);
    }
}

BusLine *partition (BusLine *start, BusLine *end, SortType sort_type) {
    BusLine *store_p = start;
    BusLine *scan_p = start;

    if (sort_type == DISTANCE){
        while (scan_p != end){
            if (scan_p -> distance < end -> distance){
                swap(scan_p, store_p);
                ++store_p;
            }
            ++scan_p;
        }
        swap(end, store_p);
    } else if (sort_type == DURATION){
        while (scan_p != end){
            if (scan_p -> duration < end -> duration){
                swap(scan_p, store_p);
                ++store_p;
            }
            ++scan_p;
        }
        swap(end, store_p);
    } else{
        while (scan_p != end){
            if (scan_p ->frequency < end -> frequency){
                swap(scan_p, store_p);
                ++store_p;
            }
            ++scan_p;
        }
        swap(end, store_p);
    }
    return store_p;
}
