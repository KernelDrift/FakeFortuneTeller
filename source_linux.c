#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ncurses.h>
#include <unistd.h>

typedef struct {
    char sentence[256];
    char noun[64];
    int sentence_index;
    int noun_index;
}Prediction;


int readFile(const char* path, char* save, int lines, int size)
{
    int linecounter = 0;

    FILE* file = fopen(path, "r");

    if (file == NULL)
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

int CallBox(const Prediction* p)
{
    static int predictionCount = 0;
    predictionCount++;

    clear();

    attron(COLOR_PAIR(1));

    mvprintw(2, 4, "FAKE FORTUNE TELLER");
    mvprintw(4, 4, "Consulting the spirits...");

    refresh();
    sleep(2);

    mvprintw(6, 4, "Prophecy #%d", predictionCount);

    attroff(COLOR_PAIR(1));

    mvprintw(8, 4, "%s %s.", p->sentence, p->noun);

    mvprintw(12, 4, "[Y] Another prophecy");
    mvprintw(13, 4, "[Q] Quit");

    refresh();

    return getch();
}

int main()
{
    int max = 30;
    srand((unsigned int)time(NULL));
    char sentences[30][256];
    char nouns[30][64];

    int random = 0;
    int random1 = 0;

    ReadSentences(sentences);
    ReadNouns(nouns);

    initscr();
    cbreak();
    noecho();

    if (has_colors())
    {
        start_color();
        init_pair(1, COLOR_MAGENTA, COLOR_BLACK);
    }

    while (1)
    {
        random = Random(max);
        random1 = Random(max);

        Prediction p;

        strcpy(p.sentence, sentences[random]);
        strcpy(p.noun, nouns[random1]);

        p.sentence_index = random;
        p.noun_index = random1;

        if (CallBox(&p) != 'y')
        break;
    }
    endwin();

    return 0;
}
