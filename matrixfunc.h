#include <stddef.h>

/* f7: сумма элементов каждой строки, результат пишется в buffer[rows] */
void row_sums(int *matptr, size_t rows, size_t cols, int *buffer);

/* f13: количество элементов, значения которых выше заданного k */
size_t count_above(int *matptr, size_t rows, size_t cols, int k);

/* f22: значение последнего отрицательного элемента при обходе по строкам,
   пишется в *value; возвращает 0 при успехе, NOT_FOUND если таких нет */
int last_negative(int *matptr, size_t rows, size_t cols, int *value);
