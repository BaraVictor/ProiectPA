#ifndef DB_MANAGER_H
#define DB_MANAGER_H

#include <stdbool.h>

#define MAX_WORD_LEN 30
#define MAX_CLUE_LEN 256

// Tipurile de direcții pentru Backtracking
typedef enum {
    HORIZONTAL,
    VERTICAL
} Direction;

// Structura principală pentru cuvinte
typedef struct {
    char text[MAX_WORD_LEN];
    char clue[MAX_CLUE_LEN];
    int r;
    int c;
    Direction dir;
    bool placed;
} Word;

// Prototipurile funcțiilor MySQL
bool connect_to_db();
bool fetch_words_from_db(const char* module_name, Word* words, int* num_words, int max_words);
bool fetch_random_7_words(Word* words, int* num_words);
void close_db();

// --- FUNCȚII NOI PENTRU REBUSUL INSTRUCTORULUI ---
bool save_custom_crossword(Word* words, int count);
bool fetch_custom_crossword(Word* words, int* num_words);

#endif // DB_MANAGER_H