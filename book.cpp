#include <algorithm>
#include <cstring>

#include "book.h"

void printBook(const Book& b)
{
	printf("\"%s\", %s - %s, %d, %s\n", b.name, b.author, b.descr, b.year, GenreName[b.genre]);
}

int fprintBook(FILE* f, const Book& b)
{
    if (fprintf(f, "%s\n%s\n%s\n%d\n%d\n", b.name, b.author, b.descr, b.year, b.genre) < 0)
        return 1;

    return 0;
}

char* inputStr(FILE* f /*= stdin*/)
{
    char* t = new char[8];

    int len = 0, cap = 8;
    int inp;

    while ((inp = fgetc(f)) != EOF && inp != '\n')
    {
        if (len + 1 >= cap)
        {
            
            char* tt = new char[cap *= 2];
            std::copy(t, t + len, tt);
            delete[] t;
            t = tt;
        }

        t[len++] = inp;
    }

    t[len++] = '\0';

    if (len < cap)
    {
        char* tt = new char[len];
        std::copy(t, t + len, tt);
        delete[] t;
        t = tt;
    }

    return t;
}

int inputBook(Book& b)
{
	printf("Input book name: ");
    char* n = inputStr();

    printf("Input author: ");
    char* a = inputStr();

    printf("Input short description: ");
    char* d = inputStr();

    bool flag = 0;

    printf("Input year of book [988, 2050]: ");
    int y;
    if (!scanf("%d", &y) || y > 2050 || y < 988)
        flag = 1;

    printf("Input number of genre: 0 - DRAMA\n1 - COMEDY\n2 - HISTORICAL\n3 - FANTASTIC\n4 - SCIENCE\n5 - OTHER\nYour choice: ");
    int g;
    if (!scanf("%d", &g) || g > 5 || g < 0)
        flag = 1;

    getchar();

    if (flag)
    {
        delete[] n;
        delete[] a;
        delete[] d;
        return 1;
    }

    b = { n, a, d, y, (Genre)g };

    return 0;
}

int finputBook(FILE* f, Book& b)
{
    char* n = inputStr(f);
    char* a = inputStr(f);
    char* d = inputStr(f);

    int y;
    int g;
    if (!fscanf(f, "%d", &y) || y > 2050 || y < 988 ||
            !fscanf(f, "%d", &g) || g > 5 || g < 0)
    {
        delete[] n;
        delete[] a;
        delete[] d;
        return 1;
    }

    fgetc(f);
    b = { n, a, d, y, (Genre)g };

    return 0;
}

void freeBook(Book& b)
{
    delete[] b.name;
    delete[] b.author;
    delete[] b.descr;
}

int changeName(Book& b)
{
    delete[] b.name;
    printf("Enter new name of book: ");
    b.name = inputStr();
    return 0;
}

int changeAuthor(Book& b)
{
    delete[] b.author;
    printf("Enter new author of book: ");
    b.author = inputStr();
    return 0;
}

int changeDescr(Book& b)
{
    delete[] b.descr;
    printf("Enter new description of book: ");
    b.descr = inputStr();
    return 0;
}

int changeYear(Book& b)
{
    printf("Input new year of book [988, 2050]: ");
    int y;
    if (!scanf("%d", &y) || y > 2050 || y < 988)
    {
        getchar();
        return 1;
    }

    getchar();

    b.year = y;
    return 0;
}

int changeGenre(Book& b)
{
    printf("Input number of new genre: 0 - DRAMA\n1 - COMEDY\n2 - HISTORICAL\n3 - FANTASTIC\n4 - SCIENCE\n5 - OTHER\nYour choice: ");
    int g;
    if (!scanf("%d", &g) || g > 5 || g < 0)
    {
        getchar();
        return 1;
    }

    getchar();

    b.genre = (Genre)g;
    return 0;
}
