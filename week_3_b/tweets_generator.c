#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "markov_chain.h"

#define MAX_TWEET_LENGTH 20
#define MAX_LINE_LENGTH 1000

static void print_func_strings(void *data_ptr) {
    char *str = (char *)data_ptr;
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '.') {
        printf("%s", str);
    } else {
        printf("%s ", str);
    }
}

int comp_func_strings(void *data_ptr1, void *data_ptr2) {
    return strcmp((char *)data_ptr1, (char *)data_ptr2);
}

void free_data_strings(void *data_ptr) {
    free(data_ptr);
}

void* copy_func_strings(void *data_ptr) {
    char *str = (char *)data_ptr;
    char *new_str = malloc(strlen(str) + 1);
    if (new_str == NULL) {
        return NULL;
    }
    strcpy(new_str, str);
    return new_str;
}

bool is_last_strings(void *data_ptr) {
    char *str = (char *)data_ptr;
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '.') {
        return true;
    }
    return false;
}


static MarkovChain* init_markov_chain() {
    MarkovChain *chain = malloc(sizeof(MarkovChain));
    if (chain == NULL) {
        return NULL;
    }

    chain->database = malloc(sizeof(LinkedList));
    if (chain->database == NULL) {
        free(chain);
        return NULL;
    }

    chain->database->first = NULL;
    chain->database->last = NULL;
    chain->database->size = 0;

    chain->print_func = print_func_strings;
    chain->comp_func = comp_func_strings;
    chain->free_data = free_data_strings;
    chain->copy_func = copy_func_strings;
    chain->is_last = is_last_strings;

    return chain;
}

static int fill_database_from_file(FILE *file, int words_to_read, MarkovChain *markov_chain) {
    char line[MAX_LINE_LENGTH];
    int words_read_count = 0;
    Node *prev_node = NULL;

    while (fgets(line, sizeof(line), file) != NULL) {
        char *word = strtok(line, " \n\r\t");

        while (word != NULL) {
            if (words_to_read != -1 && words_read_count >= words_to_read) {
                return EXIT_SUCCESS;
            }

            Node *current_node = add_to_database(markov_chain, word);
            if (current_node == NULL) {
                return EXIT_FAILURE;
            }

            if (prev_node != NULL && !markov_chain->is_last(prev_node->data->data)) {
                if (add_node_to_frequency_list(prev_node->data, current_node->data) == 1) {
                    return EXIT_FAILURE;
                }
            }

            prev_node = current_node;
            words_read_count++;

            word = strtok(NULL, " \n\r\t");
        }

        if (words_to_read != -1 && words_read_count >= words_to_read) {
            return EXIT_SUCCESS;
        }
    }
    return EXIT_SUCCESS;
}


int main(int argc, char *argv[]) {
    if (argc != 4 && argc != 5) {
        printf("Usage: invalid number of arguments\n");
        return EXIT_FAILURE;
    }

    int seed;
    sscanf(argv[1], "%d",&seed);
    srand((unsigned int)seed);
    int path;
    sscanf(argv[2], "%d",&path);
    int tweets_to_generate = path;
    int start;
    sscanf(argv[2], "%d",&start);
    int words_to_read = (argc == 5) ? start : -1;

    MarkovChain *markov_chain = init_markov_chain();
    if (markov_chain == NULL) {
        printf(ALLOCATION_ERROR_MESSAGE);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[3], "r");
    if (file == NULL) {
        printf("Error: cannot open file\n");
        free_database(&markov_chain);
        return EXIT_FAILURE;
    }

    if (fill_database_from_file(file, words_to_read, markov_chain) == EXIT_FAILURE) {
        printf(ALLOCATION_ERROR_MESSAGE);
        fclose(file);
        free_database(&markov_chain);
        return EXIT_FAILURE;
    }
    fclose(file);

    for (int i = 1; i <= tweets_to_generate; i++) {
        printf("Tweet %d: ", i);
        generate_random_sequence(markov_chain, NULL, MAX_TWEET_LENGTH);
    }

    free_database(&markov_chain);
    return EXIT_SUCCESS;
}