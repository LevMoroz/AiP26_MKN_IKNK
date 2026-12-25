#pragma once
#include "book.h"

struct darray
{
	Book* arr;
	int len;
	int cap;
};

int initDarray(darray& d);

int addBook(darray& d);
int finputDarray(darray& d);

int printDarray(darray& d);
int fprintDarray(darray& d);

int freeDarray(darray& d);

int updateBook(darray& d);
int deleteBook(darray& d);

int sort(darray& d);

int findPopularGenre(darray& d);
int selectGenre(darray& d);
