#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <string.h>

typedef struct {
    char sentence[256];
    char noun[64];
    int sentence_index;
    int noun_index;
}Prediction;


int readFile(const char* path, char* save, int lines, int size)
{
    FILE* file = NULL;
    int linecounter = 0;

    if (fopen_s(&file, path, "r") != 0)
    {
        fprintf(stderr, "Unable to open file!\n");
        return -1;
    }

    while (linecounter < lines)
    {
        char* line = save + linecounter * size;

        if (fgets(line, size, file) == NULL)
            break;

        line[strcspn(line, "\r\n")] = '\0';

        linecounter++;
    }

    fclose(file);

    return linecounter;
}

int ReadSentences(char save[30][256])
{
    char filename[] = "sentences.txt";
    int lines = 30;

    return readFile(filename, &save[0][0], lines, 256);
}

int ReadNouns(char save[30][64])
{
    char filename[] = "nouns.txt";
    int lines = 30;

    return readFile(filename, &save[0][0], lines, 64);
}

int Random(int max)
{
    return rand() % max;
}

void CallBox(const Prediction* p)
{
    static int predictionCount = 0;
    predictionCount++;

    char message[512];
    char title[64];

    snprintf(message, sizeof(message), "%s %s.",
        p->sentence, p->noun);

    snprintf(title, sizeof(title),
        "Fortune Teller #%d", predictionCount);

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleTextAttribute(console, 13);
    printf("Consulting the spirits...\n");
    Sleep(1000);
    printf("Breaking RSA-Algorithm...\n");
    Sleep(2000);
    printf("Hacking NSA...\n");
    Sleep(3000);
    SetConsoleTextAttribute(console, 7);

    MessageBoxA(NULL, message, title, MB_OK);
}

int main()
{
    int max = 30;
    srand((unsigned int)time(NULL));
    char sentences[30][256];
    char nouns[30][64];

    int random = 0;
    int random1 = 0;

    ReadSentences(&sentences);
    ReadNouns(&nouns);

    while (1)
    {
        random = Random(30);
        random1 = Random(30);

        Prediction p;

        strcpy_s(p.sentence, sizeof(p.sentence), sentences[random]);
        strcpy_s(p.noun, sizeof(p.noun), nouns[random1]);

        p.sentence_index = random;
        p.noun_index = random1;

        CallBox(&p);
    }

    return 0;
}
