#include "markov_chain.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * Get random number between 0 and max_number [0, max_number).
 * @param max_number
 * @return Random number
 */
int get_random_number(int max_number)
{
    return rand() % max_number;
}

Node* get_node_from_database(MarkovChain *markov_chain, char *data_ptr) {

    if (markov_chain == NULL || markov_chain->database == NULL) {
        return NULL;
    }

    Node *current = markov_chain->database->first;

    while (current != NULL) {
        if (strcmp(data_ptr, current->data->data) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

Node * add_to_database(MarkovChain *markov_chain, char *data_ptr) {
    Node *current = get_node_from_database(markov_chain, data_ptr);
    if (current != NULL) {
        return current;
    }

    char *new_word = (char *)malloc(strlen(data_ptr) + 1);

    if (new_word == NULL) {
        return NULL;
    }
    strcpy(new_word, data_ptr);

    MarkovNode *new_markov_node = (MarkovNode *)malloc(sizeof(MarkovNode));
    if (new_markov_node == NULL) {
        free(new_word);
        return NULL;
    }

    new_markov_node->data = new_word;
    new_markov_node->frequency_list = NULL;
    new_markov_node->frequency_list_size = 0;

    if (add(markov_chain->database, new_markov_node) == 1) {
        free(new_word);
        free(new_markov_node);
        return NULL;
    }
    return markov_chain->database->last;
}


int add_node_to_frequency_list(MarkovNode *first_node, MarkovNode *second_node) {

    for (int i = 0; i < first_node->frequency_list_size; i++) {
        if (first_node->frequency_list[i].markov_node == second_node) {
            first_node->frequency_list[i].frequency++;
            return 0;
        }
    }

    int new_size = first_node->frequency_list_size + 1;
    MarkovNodeFrequency *temp = realloc(first_node->frequency_list, new_size * sizeof(MarkovNodeFrequency));

    if (temp == NULL) {
        return 1;
    }

    first_node->frequency_list = temp;
    int last_index = first_node->frequency_list_size;
    first_node->frequency_list[last_index].markov_node = second_node;
    first_node->frequency_list[last_index].frequency = 1;
    first_node->frequency_list_size++;

    return 0;
}

void free_database(MarkovChain **ptr_chain) {

    if (ptr_chain == NULL || *ptr_chain == NULL) {
        return;
    }

    Node *current = (*ptr_chain)->database->first;
    Node *next_node;
    while (current != NULL) {
        next_node = current->next;

        if (current->data->data != NULL) {
            free(current->data->data);
        }

        if (current->data->frequency_list != NULL) {
            free(current->data->frequency_list);
        }

        if (current->data != NULL) {
            free(current->data);
        }
        free(current);

        current = next_node;
    }

    free((*ptr_chain)->database);
    free(*ptr_chain);
    *ptr_chain = NULL;
}

MarkovNode* get_first_random_node(MarkovChain *markov_chain) {
    Node *current_node;
    bool found_valid_word = false;

    while (!found_valid_word) {
        int random_index = get_random_number(markov_chain->database->size);

        current_node = markov_chain->database->first;

        for (int i = 0; i < random_index; i++) {
            current_node = current_node->next;
        }

        char *word = current_node->data->data;
        int len = strlen(word);

        if (word[len - 1] != '.') {
            found_valid_word = true;
        }
    }
    return current_node->data;
}


MarkovNode* get_next_random_node(MarkovNode *cur_markov_node) {

    int total_frequencies = 0;
    for (int i = 0; i < cur_markov_node->frequency_list_size; i++) {
        total_frequencies += cur_markov_node->frequency_list[i].frequency;
    }

    int random_val = get_random_number(total_frequencies);

    int cumulative_sum = 0;
    for (int i = 0; i < cur_markov_node->frequency_list_size; i++) {
        cumulative_sum += cur_markov_node->frequency_list[i].frequency;
        if (random_val < cumulative_sum) {
            return cur_markov_node->frequency_list[i].markov_node;
        }
    }

    return NULL;
}

void generate_tweet(MarkovNode *first_node, int max_length) {
    MarkovNode *current = first_node;

    printf("%s", current->data);
    int word_count = 1;
    while (word_count < max_length) {

        size_t len = strlen(current->data);
        if (current->data[len - 1] == '.') {
            break;
        }

        current = get_next_random_node(current);
        printf(" %s", current->data);

        word_count++;
    }
    printf("\n");
}

