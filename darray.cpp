#include <algorithm>

#include "darray.h"

void initDarray(darray& d)
{
	d.len = 0;
	d.cap = 8;
	d.arr = new Book[d.cap];
}

inline void expand(darray& d)
{
	if (d.len >= d.cap)
	{
		Book* t = new Book[d.cap *= 2];
		std::copy(d.arr, d.arr + d.len, t);
		delete[] d.arr;
		d.arr = t;
	}
}

int addBook(darray& d)
{
	expand(d);

	if (inputBook(d.arr[d.len]))
		return 1;

	++d.len;
	return 0;
}

int finputDarray(darray& d)
{
	printf("Print path to file: ");
	char* p = inputStr();
	FILE* f = fopen(p, "r");
	delete[] p;
	if (!f) return 1;

	freeDarray(d);
	initDarray(d);

	while (!feof(f))
	{
		expand(d);

		if (finputBook(f, d.arr[d.len]))
			break;

		++d.len;
	}

	fclose(f);
	printf("Loaded %d books!\n", d.len);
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

int fprintDarray(const darray& d)
{
	printf("Print path to file: ");
	char* p = inputStr();
	FILE* f = fopen(p, "w");
	delete[] p;
	if (!f) return 1;

	for (int i = 0; i < d.len; ++i)
	{
		if (fprintBook(f, d.arr[i]))
		{
			fclose(f);
			return 1;
		}
	}

	fclose(f);
	printf("Saved to file!\n");
	return 0;
}

void freeDarray(darray& d)
{
	for (int i = 0; i < d.len; ++i)
		freeBook(d.arr[i]);

	delete[] d.arr;
	d.cap = d.len = 0;
}

inline int (*changeBookFunction[5])(Book& b) = { changeName, changeAuthor, changeDescr, changeYear, changeGenre };

int updateBook(darray& d)
{
	printf("Select number of book for updating 0-%d: ", d.len - 1);
	int i;
	if (!scanf("%d", &i) || i >= d.len || i < 0)
	{
		getchar();
		return 1;
	}

	printf("What field should be updated? 0 - name of book\n1 - author\n2 - description\n3 - year\n4 - genre\nYour choice: ");
	int c;
	if (!scanf("%d", &c) || c > 4 || c < 0)
	{
		getchar();
		return 1;
	}

	getchar();
	if (changeBookFunction[c](d.arr[i]))
		return 1;

	printf("Updation completed!\n");
	return 0;
}
