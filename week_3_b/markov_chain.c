#include "markov_chain.h"

Node* get_node_from_database(MarkovChain *markov_chain, void *data_ptr) {
    if (markov_chain == NULL || markov_chain->database == NULL || data_ptr == NULL) {
        return NULL;
    }

    Node *current_node = markov_chain->database->first;

    while (current_node != NULL) {
        if (markov_chain->comp_func(current_node->data->data, data_ptr) == 0) {
            return current_node;
        }

        current_node = current_node->next;
    }

    return NULL;
}

Node* add_to_database(MarkovChain *markov_chain, void *data_ptr) {
    Node *existing_node = get_node_from_database(markov_chain, data_ptr);
    if (existing_node != NULL) {
        return existing_node;
    }

    MarkovNode *new_markov_node = malloc(sizeof(MarkovNode));
    if (new_markov_node == NULL) {
        return NULL;
    }

    new_markov_node->data = markov_chain->copy_func(data_ptr);
    if (new_markov_node->data == NULL) {
        free(new_markov_node);
        return NULL;
    }

    new_markov_node->frequency_list = NULL;
    new_markov_node->list_len = 0;

    if (add(markov_chain->database, new_markov_node) == 1) {
        markov_chain->free_data(new_markov_node->data);
        free(new_markov_node);
        return NULL;
    }

    return markov_chain->database->last;
}

int add_node_to_frequency_list(MarkovNode *first_node, MarkovNode *second_node) {
    for (int i = 0; i < first_node->list_len; i++) {
        if (first_node->frequency_list[i].markov_node == second_node) {
            first_node->frequency_list[i].frequency++;
            return 0;
        }
    }

    int new_size = first_node->list_len + 1;
    MarkovNodeFrequency *new_list = realloc(first_node->frequency_list, new_size * sizeof(MarkovNodeFrequency));

    if (new_list == NULL) {
        return 1;
    }

    first_node->frequency_list = new_list;
    first_node->frequency_list[first_node->list_len].markov_node = second_node;
    first_node->frequency_list[first_node->list_len].frequency = 1;

    first_node->list_len++;

    return 0;
}


void free_database(MarkovChain **chain_ptr) {
    if (chain_ptr == NULL || *chain_ptr == NULL) {
        return;
    }

    MarkovChain *chain = *chain_ptr;

    if (chain->database != NULL) {
        Node *current_node = chain->database->first;
        Node *next_node;

        while (current_node != NULL) {
            next_node = current_node->next;

            if (current_node->data != NULL) {
                chain->free_data(current_node->data->data);

                free(current_node->data->frequency_list);

                free(current_node->data);
            }
            free(current_node);
            current_node = next_node;
        }

        free(chain->database);
    }
    free(chain);
    *chain_ptr = NULL;
}

MarkovNode* get_first_random_node(MarkovChain *markov_chain) {
    if (markov_chain == NULL || markov_chain->database == NULL || markov_chain->database->size == 0) {
        return NULL;
    }

    Node *current_node;
    int random_index;

    do {
        random_index = rand() % markov_chain->database->size;

        current_node = markov_chain->database->first;
        for (int i = 0; i < random_index; i++) {
            current_node = current_node->next;
        }

    } while (markov_chain->is_last(current_node->data->data) == true);

    return current_node->data;
}

MarkovNode* get_next_random_node(MarkovNode *cur_markov_node) {
    if (cur_markov_node == NULL || cur_markov_node->frequency_list == NULL) {
        return NULL;
    }

    int total_frequency = 0;
    for (int i = 0; i < cur_markov_node->list_len; i++) {
        total_frequency += cur_markov_node->frequency_list[i].frequency;
    }

    int random_num = rand() % total_frequency;

    int current_sum = 0;
    for (int i = 0; i < cur_markov_node->list_len; i++) {
        current_sum += cur_markov_node->frequency_list[i].frequency;

        if (random_num < current_sum) {
            return cur_markov_node->frequency_list[i].markov_node;
        }
    }

    return NULL;
}


void generate_random_sequence(MarkovChain *markov_chain, MarkovNode *first_node, int max_length) {
    if (markov_chain == NULL) {
        return;
    }

    MarkovNode *current_node = first_node;
    if (current_node == NULL) {
        current_node = get_first_random_node(markov_chain);
    }


    int count = 0;
    while (current_node != NULL && count < max_length) {

        markov_chain->print_func(current_node->data);

        if (markov_chain->is_last(current_node->data) == true) {
            break;
        }

        current_node = get_next_random_node(current_node);
        count++;
    }
    printf("\n");
}