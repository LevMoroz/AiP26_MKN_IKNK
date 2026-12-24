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
void printDarray(const darray& d);
void fprintDarray(const darray& d);

void freeDarray(darray& d);
