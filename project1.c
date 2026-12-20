
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX 1000

struct ngram
{
    unsigned long hash;
    int count;
};

// Check whether a word is a stop-word
int stopword(char word[])
{
    char words[][10] = {
        "is", "the", "a", "an", "and", "are",
        "in", "on", "of", "to", "for", "with"
    };

    int i;

    for(i = 0; i < 12; i++)
    {
        if(strcmp(word, words[i]) == 0)
            return 1;
    }

    return 0;
}

// Generate hash value for a bigram
unsigned long hashWord(char word[])
{
    unsigned long hash = 5381;
    int i;

    for(i = 0; word[i] != '\0'; i++)
        hash = hash * 33 + word[i];

    return hash;
}

// Find whether a hash already exists
int findHash(struct ngram a[], int n, unsigned long h)
{
    int i;

    for(i = 0; i < n; i++)
    {
        if(a[i].hash == h)
            return i;
    }

    return -1;
}

// Read file and generate bigrams
int readFile(char filename[], struct ngram a[])
{
    FILE *fp;
    char word[50], previous[50] = "";
    char bigram[110];
    int n = 0, i, j;
    unsigned long h;
    int pos;

    fp = fopen(filename, "r");

    if(fp == NULL)
    {
        printf("File cannot be opened: %s\n", filename);
        return -1;
    }

    while(fscanf(fp, "%49s", word) == 1)
    {
        // Convert to lowercase and remove punctuation
        j = 0;

        for(i = 0; word[i] != '\0'; i++)
        {
            if(isalnum((unsigned char)word[i]))
                word[j++] = tolower((unsigned char)word[i]);
        }

        word[j] = '\0';

        if(word[0] == '\0' || stopword(word))
            continue;

        if(previous[0] != '\0')
        {
            strcpy(bigram, previous);
            strcat(bigram, " ");
            strcat(bigram, word);

            h = hashWord(bigram);

            pos = findHash(a, n, h);

            if(pos == -1)
            {
                if(n < MAX)
                {
                    a[n].hash = h;
                    a[n].count = 1;
                    n++;
                }
            }
            else
            {
                a[pos].count++;
            }
        }

        strcpy(previous, word);
    }

    fclose(fp);
    return n;
}

// Calculate Jaccard similarity
float jaccard(struct ngram a[], int n1,
              struct ngram b[], int n2)
{
    int i, common = 0;

    for(i = 0; i < n1; i++)
    {
        if(findHash(b, n2, a[i].hash) != -1)
            common++;
    }

    if(n1 + n2 - common == 0)
        return 0;

    return (float)common / (n1 + n2 - common) * 100;
}

// Calculate Cosine similarity
float cosine(struct ngram a[], int n1,
             struct ngram b[], int n2)
{
    int i, pos;
    float dot = 0, x = 0, y = 0;

    for(i = 0; i < n1; i++)
    {
        x += a[i].count * a[i].count;

        pos = findHash(b, n2, a[i].hash);

        if(pos != -1)
            dot += a[i].count * b[pos].count;
    }

    for(i = 0; i < n2; i++)
        y += b[i].count * b[i].count;

    if(x == 0 || y == 0)
        return 0;

    return (dot / (sqrt(x) * sqrt(y))) * 100;
}

int main()
{
    struct ngram doc1[MAX], doc2[MAX];
    int n1, n2;

    n1 = readFile("document1.txt", doc1);
    n2 = readFile("document2.txt", doc2);

    if(n1 == -1 || n2 == -1)
        return 1;

    printf("\nDocument Similarity Analyzer\n");
    printf("-----------------------------\n");

    printf("Document 1 unique bigrams: %d\n", n1);
    printf("Document 2 unique bigrams: %d\n", n2);

    printf("\nJaccard Similarity: %.2f%%\n",
           jaccard(doc1, n1, doc2, n2));

    printf("Cosine Similarity: %.2f%%\n",
           cosine(doc1, n1, doc2, n2));

    return 0;
}
