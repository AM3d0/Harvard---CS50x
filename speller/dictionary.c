// Implements a dictionary's functionality

#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 200000;

int countWords = 0;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    int index = hash(word);
    node *ptr = table[index];
    while (ptr != NULL)
    {
        char *currentWord = ptr->word;
        if (strcasecmp(currentWord, word) == 0)
        {
            return true;
        }
        ptr = ptr->next;
    }
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    int index = 0;
    int counter = 1;

    while (word[counter] != '\0' && counter <= 4)
    {
        index += ((toupper(word[counter]) - 'A') * pow(26, counter));
        counter++;
    }

    return index % N;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO
    FILE *file = fopen(dictionary, "r");

    if (file == NULL)
    {
        printf("File could not be opened");
        return false;
    }

    // Scans dictionary word by word
    char word[LENGTH + 1];
    while (fscanf(file, "%s", word) == 1)
    {
        node *n = malloc(sizeof(node)); // new free memory for a node

        if (n == NULL)
        {
            return false;
        }

        int index = hash(word); // get correct bucket

        strcpy(n->word, word); // copy word to temporary node

        // add node to bucket
        n->next = table[index];
        table[index] = n;

        countWords++;
    }
    fclose(file);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return countWords;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    for (int i = 0; i < N; i++)
    {
        node *ptr = table[i];
        while (ptr != NULL)
        {
            node *temp = ptr;
            ptr = ptr->next;
            free(temp);
        }
        table[i] = NULL;
    }
    return true;
}
