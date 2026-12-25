#pragma once
#include "book.h"

struct darray
{
	Book* arr;
	int len;
	int cap;
};

void initDarray(darray& d);

int addBook(darray& d);
int finputDarray(darray& d);

void printDarray(const darray& d);
int fprintDarray(const darray& d);

void freeDarray(darray& d);

int updateBook(darray& d);
