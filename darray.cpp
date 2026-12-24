#include <algorithm>

#include "darray.h"

void initDarray(darray& d)
{
	d.len = 0;
	d.cap = 8;
	d.arr = new Book[d.cap];
}

int addBook(darray& d)
{
	if (d.len >= d.cap)
	{
		Book* t = new Book[d.cap *= 2];
		std::copy(d.arr, d.arr + d.len, t);
		delete[] d.arr;
		d.arr = t;
	}

	if (inputBook(d.arr[d.len]))
		return 1;

	++d.len;
	return 0;
}

void printDarray(const darray& d)
{
	printf("%d Books in library:\n", d.len);
	for (int i = 0; i < d.len; ++i)
	{
		printf("%d. ", i);
		printBook(d.arr[i]);
	}
	printf("end\n");
}

void freeDarray(darray& d)
{
	for (int i = 0; i < d.len; ++i)
		freeBook(d.arr[i]);
	d.cap = d.len = 0;
}
