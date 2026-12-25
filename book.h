#pragma once

#include <cstdio>

enum Genre
{
    DRAMA,
    COMEDY,
    HISTORICAL,
    FANTASTIC,
    SCIENCE,
    OTHER
};
inline const char* GenreName[] = { "DRAMA", "COMEDY", "HISTORICAL", "FANTASTIC", "SCIENCE", "OTHER" };

struct Book
{
    char* name;
    char* author;
    char* descr;
    int year;
    Genre genre;
};

void printBook(const Book& b);
int fprintBook(FILE* f, const Book& b);

char* inputStr(FILE* f = stdin);
int inputBook(Book& b);
int finputBook(FILE* f, Book& b);

void freeBook(Book& b);

int changeName(Book& b);
int changeAuthor(Book& b);
int changeDescr(Book& b);
int changeYear(Book& b);
int changeGenre(Book& b);

void swapBook(Book& b1, Book& b2);

int cmpBookNameAsc(const Book& b1, const Book& b2);
int cmpBookNameDesc(const Book& b1, const Book& b2);
int cmpBookAuthorAsc(const Book& b1, const Book& b2);
int cmpBookAuthorDesc(const Book& b1, const Book& b2);
int cmpBookDescrAsc(const Book& b1, const Book& b2);
int cmpBookDescrDesc(const Book& b1, const Book& b2);
int cmpBookYearAsc(const Book& b1, const Book& b2);
int cmpBookYearDesc(const Book& b1, const Book& b2);
int cmpBookGenreAsc(const Book& b1, const Book& b2);
int cmpBookGenreDesc(const Book& b1, const Book& b2);
