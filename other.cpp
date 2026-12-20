#include <cstdio>
#include <cstring>
#include "other.h"

void sort(char* pcFirst, int nNumber, int size,
     void (*Swap)(void*, void*), int (*Compare)(void*, void*) )
{
    int i;
    for(i=1; i<nNumber; i++)
        for(int j=nNumber-1; j>=i; j--)
        {
            char* pCurrent = pcFirst+j*size;
            char* pPrevious = pcFirst+(j-1)*size;
            if((*Compare)( pPrevious, pCurrent ) > 0) //требуется переставить
                (*Swap)( pPrevious, pCurrent );
        }
}

void sort_desc(char* pcFirst, int nNumber, int size,
    void (*Swap)(void*, void*), int (*Compare)(void*, void*))
{
    int i;
    for (i = 1; i < nNumber; i++)
        for (int j = nNumber - 1; j >= i; j--)
        {
            char* pCurrent = pcFirst + j * size;
            char* pPrevious = pcFirst + (j - 1) * size;
            if ((*Compare)(pPrevious, pCurrent) < 0)
                (*Swap)(pPrevious, pCurrent);
        }
}

void swap_int(void* p1, void* p2)
{
    int t = *(int*)p1;
    *(int*)p1 = *(int*)p2;
    *(int*)p2 = t;
}

int cmp_int(void* p1, void* p2)
{
    return *(int*)p1 - *(int*)p2;
}

void swap_double(void* p1, void* p2)
{
    double t = *(double*)p1;
    *(double*)p1 = *(double*)p2;
    *(double*)p2 = t;
}

int cmp_double(void* p1, void* p2)
{
    double t = *(double*)p1 - *(double*)p2;
    return t > 0 ? 1 : t == 0 ? 0 : -1;
}

void swap_str(void* p1, void* p2)
{
    char* t = *(char**)p1;
    *(char**)p1 = *(char**)p2;
    *(char**)p2 = t;
}

int cmp_str(void* p1, void* p2)
{
    char* str1 = *(char**)p1;
    char* str2 = *(char**)p2;

    while (*str1 && *str1 == *str2)
    {
        ++str1;
        ++str2;
    }

    return (unsigned char)*str1 - (unsigned char)*str2;
}

double add(double d1, double d2)
{
    return d1 + d2;
}

double sub(double d1, double d2)
{
    return d1 - d2;
}

double mul(double d1, double d2)
{
    return d1 * d2;
}

double div(double d1, double d2)
{
    return d1 / d2;
}

void print_max(int* a, int n)
{
    int m = a[0];
    for (int i = 1; i < n; ++i)
        if (a[i] > m)
            m = a[i];
    printf("%d\n", m);
}

void print_min(int* a, int n)
{
    int m = a[0];
    for (int i = 1; i < n; ++i)
        if (a[i] < m)
            m = a[i];
    printf("%d\n", m);
}

void sort_asc(int* a, int n)
{
    sort((char*)a, n, sizeof(int), swap_int, cmp_int);
    for (int i = 0; i < n; ++i)
        printf("%d ", a[i]);
    printf("\n");
}

void sort_desc(int* a, int n)
{
    sort_desc((char*)a, n, sizeof(int), swap_int, cmp_int);
    for (int i = 0; i < n; ++i)
        printf("%d ", a[i]);
    printf("\n");
}

double integrate(double (*f)(double), double a, double b, int n)
{
    double s = 0;
    double h = (b - a) / n;
    double i = a;

    for (int c = 0; c < n; ++c)
    {
        s += f((i + i + h) / 2) * h;
        i += h;
    }

    return s;
}

Book& initBook(Book& b, const char* n, const char* a, const char* d, int y, Genre g)
{
    char* nn = new char[strlen(n) + 1];
    strcpy(nn, n);
    char* na = new char[strlen(a) + 1];
    strcpy(na, a);
    char* nd = new char[strlen(d) + 1];
    strcpy(nd, d);

    b = { nn, na, nd, y, g };
    return b;
}

void printBook(const Book& b)
{
    printf("\"%s\", %s - %s, %d, %s\n", b.name, b.author, b.descr, b.year, GenreName[b.genre]);
}

void inputBook(Book& b)
{
    char nb[256];
    char ab[256];
    char db[256];
    int yb;
    int gb;

    while (true)
    {
        if (scanf(" %255[^\n] %255[^\n] %255[^\n] %d %d", nb, ab, db, &yb, &gb) == 5 &&
            1253 <= yb && yb <= 2035 && Genre::DRAMA <= gb && gb <= Genre::OTHER)
        {
            initBook(b, nb, ab, db, yb, (Genre)gb);
            break;
        }
        printf("Error, try again!\n");
    }
}

void closeBook(Book& b)
{
    delete[] b.name;
    delete[] b.author;
    delete[] b.descr;
}
