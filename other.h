#pragma once
//Прототипы используемых в данном задании функций:

void sort(char* pcFirst, int nNumber, int size,
     void (*Swap)(void*, void*), int (*Compare)(void*, void*) );
void swap_int(void* p1, void* p2);
int cmp_int(void* p1, void* p2);

void swap_double(void* p1, void* p2);
int cmp_double(void* p1, void* p2);

void swap_str(void* p1, void* p2);
int cmp_str(void* p1, void* p2);

double add(double d1, double d2);
double sub(double d1, double d2);
double mul(double d1, double d2);
double div(double d1, double d2);

void print_max(int* a, int n);
void print_min(int* a, int n);
void sort_asc(int* a, int n);
void sort_desc(int* a, int n);

double integrate(double (*f)(double), double a, double b, int n);

enum Genre
{
    DRAMA,
    COMEDY,
    HISTORICAL,
    FANTASTIC,
    OTHER
};
inline const char* GenreName[] = { "DRAMA", "COMEDY", "HISTORICAL", "FANTASTIC", "OTHER" };

struct Book
{
    char* name;
    char* author;
    char* descr;
    int year;
    Genre genre;
};

Book& initBook(Book& b, const char* n, const char* a, const char* d, int y, Genre g);
void printBook(const Book& b);
void inputBook(Book& b);
void closeBook(Book& b);
