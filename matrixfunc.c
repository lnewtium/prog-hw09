#include "matrixfunc.h"

/* f7: сумма элементов каждой строки */
void
row_sums(int *matptr, size_t rows, size_t cols, int *buffer)
{
  int *row_start;
  int *row_end;
  int *p;
  int sum;

  for (size_t i = 0; i < rows; i++)
  {
    sum = 0;
    row_start = matptr + i * cols;
    row_end = row_start + cols;
    for (p = row_start; p < row_end; p++)
      sum += *p;
    *(buffer + i) = sum;
  }
}

/* f13: количество элементов выше k */
size_t
count_above(int *matptr, size_t rows, size_t cols, int k)
{
  int *end;
  int *p;
  size_t count = 0;

  end = matptr + rows * cols;
  for (p = matptr; p < end; p++)
  {
    if (*p > k)
      count++;
  }
  return count;
}

/* f22: последний отрицательный элемент при обходе по строкам */
int
last_negative(int *matptr, size_t rows, size_t cols, int *value)
{
  int *p;
  int res = -1;

  for (p = matptr + rows * cols; p-- > matptr;)
  {
    if (*p < 0)
    {
      *value = *p;
      res = 0;
      break;
    }
  }
  return res;
}
