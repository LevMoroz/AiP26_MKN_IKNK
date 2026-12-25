#include <algorithm>

#include "darray.h"

int initDarray(darray& d)
{
	d.len = 0;
	d.cap = 8;
	d.arr = new Book[d.cap];
	return 0;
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

int printDarray(darray& d)
{
	printf("%d Books in library:\n", d.len);
	for (int i = 0; i < d.len; ++i)
	{
		printf("%d. ", i);
		printBook(d.arr[i]);
	}
	printf("end\n");
	return 0;
}

int fprintDarray(darray& d)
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

int freeDarray(darray& d)
{
	for (int i = 0; i < d.len; ++i)
		freeBook(d.arr[i]);

	delete[] d.arr;
	d.cap = d.len = 0;
	return 0;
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

int deleteBook(darray& d)
{
	printf("Enter name of book for deleting: ");
	char* name = inputStr();

	int count = 0;
	for (int i = 0; i < d.len; ++i)
		if (!strcmp(name, d.arr[i].name))
		{
			++count;
			freeBook(d.arr[i]);

			for (int j = i; j < d.len - 1; ++j)
				d.arr[j] = d.arr[j + 1];

			--d.len;

			if (d.len < d.cap / 2 && d.cap > 8)
			{
				Book* t = new Book[d.cap /= 2];
				std::copy(d.arr, d.arr + d.len, t);
				delete[] d.arr;
				d.arr = t;
			}
		}

	delete[] name;

	printf("Deleted %d book!\n", count);
	if (count == 0)
		return 1;

	return 0;
}

inline int (*cmp[2][5])(const Book& b1, const Book& b2) =
{
	{ cmpBookNameAsc, cmpBookAuthorAsc, cmpBookDescrAsc, cmpBookYearAsc, cmpBookGenreAsc },
	{ cmpBookNameDesc, cmpBookAuthorDesc, cmpBookDescrDesc, cmpBookYearDesc, cmpBookGenreDesc }
};

int sort(darray& d)
{
	printf("Choose field of book for sorting: 0 - name\n1 - author\n2 - description\n3 - year\n4 - Genre\nYour choice: ");
	int ind;
	if (!scanf("%d", &ind) || ind > 4 || ind < 0)
	{
		getchar();
		return 1;
	}

	printf("Choose type of sorting: 0 - up, 1 - down\nYour choice: ");
	int t;
	if (!scanf("%d", &t) || t > 1 || t < 0)
	{
		getchar();
		return 1;
	}

	getchar();

	int (*f)(const Book& b1, const Book& b2) = cmp[t][ind];

	for (int i = 0; i < d.len - 1; ++i)
		for (int j = 0; j < d.len - i - 1; ++j)
			if (f(d.arr[j], d.arr[j + 1]) > 0)
				swapBook(d.arr[j], d.arr[j + 1]);

	printf("Sort completed!\n");
	return 0;
}

int findPopularGenre(darray& d)
{
	int cnt[6]{};

	for (int i = 0; i < d.len; ++i)
		++cnt[d.arr[i].genre];

	int m = 5;
	for (int i = 0; i < 6; ++i)
		if (cnt[i] > cnt[m])
			m = i;

	printf("The most popular genre is... %s with %d books!\n", GenreName[m], cnt[m]);
	return 0;
}

int selectGenre(darray& d)
{
	printf("Select genre: 0 - DRAMA\n1 - COMEDY\n2 - HISTORICAL\n3 - FANTASTIC\n4 - SCIENCE\n5 - OTHER\nYour choice: ");
	int g;
	if (!scanf("%d", &g) || g > 5 || g < 0)
	{
		getchar();
		return 1;
	}

	getchar();
	
	int cnt = 0;
	for (int i = 0; i < d.len; ++i)
		if (d.arr[i].genre == g)
		{
			++cnt;
			printf("%d. ", i);
			printBook(d.arr[i]);
		}

	printf("All %d books!\n", cnt);
	return 0;
}
