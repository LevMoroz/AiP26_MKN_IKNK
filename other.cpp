#include <cassert>
#include <iostream>
#include <cstdarg>

using std::cout;
using std::endl;

#include "other.h"

int inc_by_value(int v)
{
	return v + 1;
}

void inc_by_pointer(int* pv)
{
	++*pv;
}

void inc_by_reference(int& v)
{
	++v;
}

void swap(int* xp, int* yp)
{
	int t = *xp;
	*xp = *yp;
	*yp = t;
}

void swap(int& x, int& y)
{
	int t = x;
	x = y;
	y = t;
}

int min(const int* a, int len)
{
	assert(len > 0 && a);

	int m = a[0];

	for (int i = 1; i < len; ++i)
		if (a[i] < m)
			m = a[i];

	return m;
}

int min(const int* const* a, int rows, int cols) //
{
	assert(rows > 0 && cols > 0 && a);
	
	int m = a[0][0];

	for (int i = 0; i < rows; ++i)
	{
		int m_r = min(a[i], cols);
		if (m_r < m)
			m = m_r;
	}

	return m;
}

int my_str_cmp(const char* str1, const char* str2)
{
	while (*str1 && *str1 == *str2)
	{
		++str1;
		++str2;
	}

	return (unsigned char)*str1 - (unsigned char)*str2; // Для корректной работы с русским алфавитом, например
}

int day_of_year(int day, int month, int year, const int (*part)[2][12])
{
	int type = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0) ? 1 : 0;

	assert(part && 1 <= month && month <= 12 && 1 <= day && day <= (*part)[type][month - 1]);
	
	int num = 0;
	for (int i = 0; i < month - 1; ++i)
		num += (*part)[type][i];

	return num + day;
}

void day_of_month(int num, int year, int& day, int& month, const int (*part)[2][12])
{
	int type = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0) ? 1 : 0;

	assert(1 <= num && num <= 365 + type && part);

	int i = 0;
	for (; num > (*part)[type][i]; ++i)
		num -= (*part)[type][i];

	day = num;
	month = i + 1;
}

void print_array(const int* a, int len)
{
	assert(a && len >= 0);
	for (int i = 0; i < len; ++i)
		cout << a[i] << ' ';
	cout << endl;
}

int add_unique(int*& arr, int& len, int new_value)
{
	assert(arr && len >= 0);
	for (int i = 0; i < len; ++i)
		if (arr[i] == new_value)
			return 1;

	int* arr2 = new int[len + 1];
	for (int i = 0; i < len; ++i)
		arr2[i] = arr[i];

	arr2[len++] = new_value;
	delete[] arr;
	arr = arr2;

	return 0;
}

int sumN(int n)
{
	assert(n > 0);
	return n != 1 ? n + sumN(n - 1) : 1;
}

int encoded32_size(int raw_size)
{
	return (raw_size * 8 + 4) / 5;
}

int decoded32_size(int encode_size)
{
	return encode_size * 5 / 8;
}

const static char alp[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ123456";

inline static int get_bit(const char* data, int raw_size , int n)
{
	return n < raw_size * 8 ? (data[n / 8] >> 7 - n % 8) & 1 : 0;
}

int encode32(const char* raw_data, int raw_size, char* dst)
{
	if (!raw_data || raw_size <= 0 || !dst)
		return 1;

	int cur_bit = 0;
	for (int i = 0; i < encoded32_size(raw_size); ++i)
	{
		int cur_char = 0;
		for (int j = 0; j < 5; ++j)
			cur_char |= get_bit(raw_data, raw_size, cur_bit++) << 4 - j;

		dst[i] = alp[cur_char];
	}

	return 0;
}

inline static void set_bit(char* data, int len, int pos, int bit)
{
	if (pos < len * 8)
	{
		data[pos / 8] &= ~(1u << 7 - pos % 8);
		data[pos / 8] |= bit << 7 - pos % 8;
	}
}

int decode32(const char* encoded_data, int encoded_size, char* dst)
{
	if (!encoded_data || encoded_size <= 0 || !dst)
		return 1;

	for (int i = 0; i < encoded_size; ++i)
		if (!(65 <= encoded_data[i] && encoded_data[i] <= 90 || 49 <= encoded_data[i] && encoded_data[i] <= 54))
			return 2;

	int cur_bit = 0;
	int len = decoded32_size(encoded_size);
	for (int i = 0; i < encoded_size; ++i)
	{
		int cur_i;
		for (int j = 0; j < 32; ++j)
			if (alp[j] == encoded_data[i])
			{
				cur_i = j;
				break;
			}

		for (int j = 0; j < 5; ++j)
			set_bit(dst, len, cur_bit++, (cur_i >> 4 - j) & 1);
	}

	return 0;
}

void var_args(int n1, ...)
{
	if (n1 == 0)
		cout << 0 << endl;
	else
	{
		int total = 1;
		va_list p;
		va_start(p, n1);

		while (va_arg(p, int) != 0)
			++total;

		cout << total << endl;
		cout << "    " << n1 << ' ';
		va_start(p, n1);
		for (int i = 0; i < total - 1; ++i)
			cout << va_arg(p, int) << ' ';
		cout << endl;
		va_end(p);
	}
}

int* my_min(int* a, int len)
{
	assert(len > 0 && a);

	int* mp = a;

	for (int i = 1; i < len; ++i)
		if (a[i] < *mp)
			mp = a + i;

	return mp;
}
