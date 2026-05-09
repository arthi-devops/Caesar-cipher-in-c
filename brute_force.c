#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT   4096
#define MAX_RESULTS   25

static const double ENGLISH_FREQ[26] = {
    8.167, 1.492, 2.782, 4.253, 12.702, 2.228, 2.015, 6.094, 6.966, 0.153, 
    0.772, 4.025, 2.406, 6.749, 7.507, 1.929, 0.095, 5.987, 6.327, 9.056, 
    2.758, 0.978, 2.360, 0.150, 1.974, 0.074
};

static const char *COMMON_WORDS[] = {
    "the","a","an","i","you","he","she","it","we","they","me","him","her",
    "us","them","my","your","his","its","our","their","is","are","was","were",
    "be","been","have","has","had","do","did","does","will","would","could",
    "should","may","might","shall","can","go","went","come","came","said",
    "say","get","got","make","made","know","think","take","see","look","want",
    "give","use","find","tell","in","on","at","to","of","for","with","by",
    "from","up","about","into","through","during","and","but","or","nor","so",
    "yet","if","than","then","that","this","these","those","time","year",
    "people","way","day","man","woman","child","world","life","hand","part",
    "place","case","week","point","work","city","name","home","school",
    "country","water","food","car","house","money","book","word","back",
    "door","face","night","thing","hello","please","thank","thanks","yes","no", NULL
};

typedef struct {
    int    shift;
    char   text[MAX_INPUT];
    double score;
    int    word_hits;
} Result;

static char decrypt_char(char c, int shift) {
    if (isupper(c)) return (char)(((c - 'A' - shift + 26) % 26) + 'A');
    if (islower(c)) return (char)(((c - 'a' - shift + 26) % 26) + 'a');
    return c;
}

static void decrypt_string(const char *input, int shift, char *output) {
    int i;
    for (i = 0; input[i] != '\0'; i++)
        output[i] = decrypt_char(input[i], shift);
    output[i] = '\0';
}

static double letter_frequency_score(const char *text) {
    double count[26] = {0}, total = 0;
    for (int i = 0; text[i]; i++) {
        if (isalpha(text[i])) {
            count[tolower(text[i]) - 'a']++;
            total++;
        }
    }
    if (total < 1) return 0.0;
    double chi = 0.0;
    for (int i = 0; i < 26; i++) {
        double observed = count[i] / total * 100.0;
        double expected = ENGLISH_FREQ[i];
        double diff = observed - expected;
        chi += (diff * diff) / (expected + 1e-9);
    }
    return 1000.0 / (chi + 1.0);
}

static int word_match_score(const char *text) {
    char lower[MAX_INPUT];
    int j = 0;
    for (int i = 0; text[i] && j < MAX_INPUT - 2; i++) {
        char c = (char)tolower(text[i]);
        lower[j++] = isalpha(c) ? c : ' ';
    }
    lower[j] = '\0';
    int hits = 0;
    for (int i = 0; COMMON_WORDS[i] != NULL; i++) {
        const char *w = COMMON_WORDS[i];
        size_t wl = strlen(w);
        const char *pos = lower;
        while ((pos = strstr(pos, w)) != NULL) {
            int before_ok = (pos == lower) || (*(pos - 1) == ' ');
            int after_ok = (*(pos + wl) == '\0') || (*(pos + wl) == ' ');
            if (before_ok && after_ok) hits++;
            pos++;
        }
    }
    return hits;
}

static int compare_results(const void *a, const void *b) {
    const Result *ra = (const Result *)a;
    const Result *rb = (const Result *)b;
    if (rb->score > ra->score) return 1;
    if (rb->score < ra->score) return -1;
    return 0;
}

int main(void) {
    char input[MAX_INPUT];
    Result results[MAX_RESULTS];

    if (!fgets(input, sizeof(input), stdin)) return 1;
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') input[--len] = '\0';

    for (int shift = 1; shift <= 25; shift++) {
        results[shift - 1].shift = shift;
        decrypt_string(input, shift, results[shift - 1].text);
        results[shift - 1].score = letter_frequency_score(results[shift - 1].text) + (word_match_score(results[shift - 1].text) * 15.0);
        results[shift - 1].word_hits = word_match_score(results[shift - 1].text);
    }

    qsort(results, MAX_RESULTS, sizeof(Result), compare_results);

    // --- ONLY PRINTING THE QUICK REFERENCE TABLE ---
   printf("========================================================================\n");
printf("                        QUICK REFERENCE TABLE                            \n");
printf("========================================================================\n\n");

printf("  %-6s %-10s %-12s %s\n", 
       "Shift", "Score", "Word Hits", "Decrypted Text (first 50 chars)");

printf("------------------------------------------------------------------------\n");

for (int i = 0; i < MAX_RESULTS; i++) {
    char preview[51];
    strncpy(preview, results[i].text, 50);
    preview[50] = '\0';

    printf("  %-6d %-10.2f %-12d %s\n",
           results[i].shift,
           results[i].score,
           results[i].word_hits,
           preview);
}

printf("\n========================================================================\n");
printf("  Done. The decryption with the highest score is most likely correct.\n");
printf("========================================================================\n");
    return 0;
}