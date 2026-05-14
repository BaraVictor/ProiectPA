#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <mysql.h>
#include "db_manager.h"

// Variabila globală internă pentru conexiune
MYSQL *conn;

bool connect_to_db() {
    conn = mysql_init(NULL);
    if (conn == NULL) {
        fprintf(stderr, "Eroare la initializarea MySQL: %s\n", mysql_error(conn));
        return false;
    }

    // CONECTARE: Asigură-te că "root" și "root" sunt userul și parola ta corecte!
    if (mysql_real_connect(conn, "localhost", "root", "root", "gamification_db", 3306, NULL, 0) == NULL) {
        fprintf(stderr, "Eroare la conectarea la baza de date: %s\n", mysql_error(conn));
        mysql_close(conn);
        return false;
    }

    return true;
}

bool fetch_words_from_db(const char* module_name, Word* words, int* num_words, int max_words) {
    char query[512];
    snprintf(query, sizeof(query), "SELECT word, clue FROM Dictionary WHERE module_name = '%s' ORDER BY LENGTH(word) DESC", module_name);

    if (mysql_query(conn, query)) return false;

    MYSQL_RES *result = mysql_store_result(conn);
    if (result == NULL) return false;

    int count = 0;
    MYSQL_ROW row;

    while ((row = mysql_fetch_row(result)) && count < max_words) {
        strncpy(words[count].text, row[0], MAX_WORD_LEN - 1);
        words[count].text[MAX_WORD_LEN - 1] = '\0';

        strncpy(words[count].clue, row[1], MAX_CLUE_LEN - 1);
        words[count].clue[MAX_CLUE_LEN - 1] = '\0';

        words[count].placed = false;
        count++;
    }

    *num_words = count;
    mysql_free_result(result);
    return true;
}

bool fetch_random_7_words(Word* words, int* num_words) {
    const char* query = "SELECT word, clue FROM (SELECT word, clue FROM Dictionary WHERE module_name = 'Modulul 7' ORDER BY RAND() LIMIT 7) as subq ORDER BY LENGTH(word) DESC";

    if (mysql_query(conn, query)) return false;

    MYSQL_RES *result = mysql_store_result(conn);
    if (result == NULL) return false;

    int count = 0;
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result)) && count < 7) {
        strncpy(words[count].text, row[0], MAX_WORD_LEN - 1);
        words[count].text[MAX_WORD_LEN - 1] = '\0';

        strncpy(words[count].clue, row[1], MAX_CLUE_LEN - 1);
        words[count].clue[MAX_CLUE_LEN - 1] = '\0';

        words[count].placed = false;
        count++;
    }

    *num_words = count;
    mysql_free_result(result);
    return true;
}

// --- LOGICA PENTRU REBUSUL CUSTOM (INSTRUCTOR) ---

bool save_custom_crossword(Word* words, int count) {
    // 1. Ștergem vechiul rebus al instructorului pentru a face loc celui nou
    if (mysql_query(conn, "DELETE FROM Dictionary WHERE module_name = 'Custom'")) {
        fprintf(stderr, "Eroare la stergerea vechiului rebus: %s\n", mysql_error(conn));
        return false;
    }

    // 2. Inserăm cele 7 cuvinte noi
    for (int i = 0; i < count; i++) {
        char query[1024];
        snprintf(query, sizeof(query),
                 "INSERT INTO Dictionary (word, clue, module_name) VALUES ('%s', '%s', 'Custom')",
                 words[i].text, words[i].clue);

        if (mysql_query(conn, query)) {
            fprintf(stderr, "Eroare la inserarea cuvantului: %s\n", mysql_error(conn));
            return false;
        }
    }
    return true;
}

bool fetch_custom_crossword(Word* words, int* num_words) {
    char query[512] = "SELECT word, clue FROM Dictionary WHERE module_name = 'Custom' ORDER BY LENGTH(word) DESC";

    if (mysql_query(conn, query)) return false;

    MYSQL_RES *result = mysql_store_result(conn);
    if (result == NULL) return false;

    int count = 0;
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result)) && count < 7) {
        strncpy(words[count].text, row[0], MAX_WORD_LEN - 1);
        words[count].text[MAX_WORD_LEN - 1] = '\0';

        strncpy(words[count].clue, row[1], MAX_CLUE_LEN - 1);
        words[count].clue[MAX_CLUE_LEN - 1] = '\0';

        words[count].placed = false;
        count++;
    }

    *num_words = count;
    mysql_free_result(result);
    return true;
}

void close_db() {
    if (conn != NULL) {
        mysql_close(conn);
    }
}