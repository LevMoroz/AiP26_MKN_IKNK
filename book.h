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
