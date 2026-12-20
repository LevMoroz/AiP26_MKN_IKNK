#include <algorithm>
#include "matrix.h"

void m_zero(Matrix& A, int m, int n)
{
	A.data = new double[m * n]{};
	A.m = m;
	A.n = n;
}

void m_id(Matrix& A, int n)
{
	A.data = new double[n * n]{};
	A.m = n;
	A.n = n;

	for (int i = 0; i < n; ++i)
		A.data[i * n + i] = 1.0;
}

void m_free(Matrix& A)
{
	delete[] A.data;
}

void m_copy(Matrix& dst, const Matrix& src)
{
	m_free(dst);
	dst.data = new double[src.m * src.n];
	std::copy(src.data, src.data + src.m * src.n, dst.data);
}

int m_width(const Matrix& A)
{
	return A.n;
}

int m_height(const Matrix& A)
{
	return A.m;
}

double m_get(const Matrix& A, int i, int j)
{
	return A.data[i * A.n + j];
}

void m_set(Matrix& A, int i, int j, double value)
{
	A.data[i * A.n + j] = value;
}

int m_add(Matrix& A, const Matrix& B)
{
	if (A.m != B.m || A.n != B.n)
		return 1;

	for (int i = 0; i < A.n * A.m; ++i)
		A.data[i] += B.data[i];

	return 0;
}

void m_neg(Matrix& A)
{
	for (int i = 0; i < A.n * A.m; ++i)
		A.data[i] = -A.data[i];
}

int m_mult(const Matrix& A, const Matrix& B, Matrix& dst)
{
	if (A.n != B.m || A.m != dst.m || B.n != dst.n)
		return 1;

	for (int i = 0; i < A.m; ++i)
		for (int j = 0; j < B.n; ++j)
		{
			int cur = i * B.n + j;
			dst.data[cur] = 0.0;
			for (int k = 0; k < A.n; ++k)
				dst.data[cur] += A.data[i * A.n + k] * B.data[k * B.n + j];
		}

	return 0;
}

void m_print(const Matrix& a)
{
	for (int i = 0; i < a.m; ++i)
	{
		for (int j = 0; j < a.n; ++j)
			printf("%.0lf ", a.data[i * a.n + j]);
		printf("\n");
	}
	printf("\n");
}

void m_print_data(const Matrix& a)
{
	for (int i = 0; i < a.m * a.n; ++i)
		printf("%.0lf ", a.data[i]);
	printf("\n");
}
