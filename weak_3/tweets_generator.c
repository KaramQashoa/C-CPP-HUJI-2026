#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "markov_chain.h"
#define NUM_ARGS_ERROR "Usage: invalid number of arguments\n"
#define FILE_PATH_ERROR "Error: incorrect file path\n"
#define WORDS_ARG_COUNT 5
#define SEED_ARG_COUNT 6
#define READ_ALL_WORDS -1
#define MAX_LINE_LENGTH 1000
#define DECIMAL_BASE 10
#define MAX_TWEET_WORDS 20

int fill_database(FILE *fp, int words_to_read, MarkovChain *markov_chain) {
    char line[MAX_LINE_LENGTH];
    char delimiters[] = " \n\r\t";
    int words_read = 0;

    MarkovNode *prev_node = NULL;

    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        char *word = strtok(line, delimiters);

        while (word != NULL) {
            if (words_to_read != -1 && words_read >= words_to_read) {
                return 0;
            }

            Node *current_node = add_to_database(markov_chain, word);
            if (current_node == NULL) {
                return 1;
            }

            if (prev_node != NULL) {
                if (add_node_to_frequency_list(prev_node, current_node->data) == 1) {
                    return 1;
                }
            }

            int len = strlen(word);
            if (word[len - 1] == '.') {
                prev_node = NULL;
            } else {
                prev_node = current_node->data;
            }
            words_read++;
            word = strtok(NULL, delimiters);
        }
    }
    return 0;
}

MarkovChain* init_markov_chain() {
    MarkovChain *markov_chain = malloc(sizeof(MarkovChain));
    if (markov_chain == NULL) {
        printf("%s", ALLOCATION_ERROR_MESSAGE);
        return NULL;
    }

    markov_chain->database = malloc(sizeof(LinkedList));
    if (markov_chain->database == NULL) {
        printf("%s", ALLOCATION_ERROR_MESSAGE);
        free(markov_chain);
        return NULL;
    }

    markov_chain->database->first = NULL;
    markov_chain->database->last = NULL;
    markov_chain->database->size = 0;

    return markov_chain;
}

void generate_all_tweets(int num_tweets, MarkovChain *markov_chain, char *seed_word) {
    for (int i = 1; i <= num_tweets; i++) {
        MarkovNode *first_node;

        if (seed_word != NULL) {
            Node *start_node = get_node_from_database(markov_chain, seed_word);
            first_node = start_node->data;
        } else {
            first_node = get_first_random_node(markov_chain);
        }

        printf("Tweet %d: ", i);
        generate_tweet(first_node, MAX_TWEET_WORDS);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 4 || argc > SEED_ARG_COUNT) {
        printf("%s", NUM_ARGS_ERROR);
        return EXIT_FAILURE;
    }

    unsigned int seed = (unsigned int)strtol(argv[1], NULL, DECIMAL_BASE);
    int num_tweets = (int)strtol(argv[2], NULL, DECIMAL_BASE);
    char *file_path = argv[3];
    int words_to_read = (argc >= WORDS_ARG_COUNT) ? (int)strtol(argv[4], NULL, DECIMAL_BASE) : -1;
    char *seed_word = (argc == SEED_ARG_COUNT) ? argv[5] : NULL;

    srand(seed);

    FILE *fp = fopen(file_path, "r");
    if (fp == NULL) {
        printf("%s", FILE_PATH_ERROR);
        return EXIT_FAILURE;
    }

    MarkovChain *markov_chain = init_markov_chain();
    if (markov_chain == NULL) {
        fclose(fp);
        return EXIT_FAILURE;
    }

    if (fill_database(fp, words_to_read, markov_chain) != 0) {
        printf("%s", ALLOCATION_ERROR_MESSAGE);
        free_database(&markov_chain);
        fclose(fp);
        return EXIT_FAILURE;
    }

    generate_all_tweets(num_tweets, markov_chain, seed_word);

    free_database(&markov_chain);
    fclose(fp);

    return EXIT_SUCCESS;
}