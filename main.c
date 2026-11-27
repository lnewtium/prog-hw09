#include <stdio.h>
#include "matrixfunc.h"

#define MAX_ROWS 10
#define MAX_COLS 10

void
print_menu()
{
  printf("\n");
  printf("a  Задать размер матрицы (строки, столбцы)\n");
  printf("b  Заполнить матрицу\n");
  printf("c  Представление матрицы (значения, адреса элементов)\n");
  printf("d  Сумма элементов каждой строки\n");
  printf("e  Количество элементов выше заданного k\n");
  printf("f  Последний отрицательный элемент (обход по строкам)\n");
  printf("g  Выход\n");
}

void
clear_input()
{
  int c;

  while ((c = getchar()) != EOF && c != '\n')
    ;
}

int
read_size(char *prompt, size_t *value, size_t max)
{
  int status;

  printf("%s", prompt);
  fflush(stdout);
  status = scanf("%zu", value);
  if (status == EOF)
  {
    printf("\nКонец файла, завершение работы\n");
    return EOF;
  }
  clear_input();
  if (status != 1 || *value == 0 || *value > max)
  {
    printf("Некорректный размер, нужно число от 1 до %zu\n", max);
    return 1;
  }
  return 0;
}

int
fill_matrix(int *mat, size_t rows, size_t cols)
{
  int *end;
  int *p;
  int status;

  printf("Введите %zu целых чисел (по строкам):\n", rows * cols);
  end = mat + rows * cols;
  for (p = mat; p < end; p++)
  {
    status = scanf("%d", p);
    if (status == EOF)
    {
      printf("\nКонец файла: заполнение прервано\n");
      return 1;
    }
    if (status != 1)
    {
      clear_input();
      printf("Некорректное значение: заполнение прервано\n");
      return 1;
    }
  }
  clear_input();
  return 0;
}

void
show_matrix(int *mat, size_t rows, size_t cols)
{
  int *row_start;
  int *row_end;
  int *p;
  size_t j;

  printf("Матрица %zu x %zu, значения и адреса элементов:\n", rows, cols);
  for (size_t i = 0; i < rows; i++)
  {
    row_start = mat + i * cols;
    row_end = row_start + cols;
    for (p = row_start, j = 0; p < row_end; p++, j++)
      printf("  [%zu][%zu] = %6d  адрес: %p\n", i, j, *p, (void *)p);
  }
}

int
read_int(char *prompt, int *value)
{
  int status;

  printf("%s", prompt);
  fflush(stdout);
  status = scanf("%d", value);
  if (status == EOF)
  {
    printf("\nКонец файла, завершение работы\n");
    return EOF;
  }
  clear_input();
  if (status != 1)
  {
    printf("Некорректный ввод, нужно целое число\n");
    return 1;
  }
  return 0;
}

int
main()
{
  int matrix[MAX_ROWS][MAX_COLS];
  int rowbuf[MAX_ROWS];
  int value;
  int status;
  int filled = 0;
  size_t rows = 0;
  size_t cols = 0;
  char cmd;

  for (;;)
  {
    print_menu();
    printf("Выберите пункт: ");
    fflush(stdout);
    status = scanf(" %c", &cmd);
    if (status == EOF)
    {
      printf("\nКонец файла, завершение работы\n");
      break;
    }
    clear_input();
    switch (cmd)
    {
    case 'a':
      status = read_size("Строки (1-10): ", &rows, MAX_ROWS);
      if (status == 0)
        status = read_size("Столбцы (1-10): ", &cols, MAX_COLS);
      if (status == 0)
      {
        filled = 0;
        printf("Размер матрицы: %zu x %zu\n", rows, cols);
      }
      if (status == EOF)
        goto done;
      break;
    case 'b':
      if (rows == 0 || cols == 0)
      {
        printf("Сначала задайте размер матрицы (пункт a)\n");
        break;
      }
      if (fill_matrix(*matrix, rows, cols) == 0)
      {
        filled = 1;
        printf("Матрица заполнена\n");
      }
      break;
    case 'c':
      if (!filled)
      {
        printf("Сначала заполните матрицу (пункт b)\n");
        break;
      }
      show_matrix(*matrix, rows, cols);
      break;
    case 'd':
      if (!filled)
      {
        printf("Сначала заполните матрицу (пункт b)\n");
        break;
      }
      row_sums(*matrix, rows, cols, rowbuf);
      printf("Суммы элементов по строкам:\n");
      for (size_t i = 0; i < rows; i++)
        printf("  строка %zu: %d\n", i, rowbuf[i]);
      break;
    case 'e':
      if (!filled)
      {
        printf("Сначала заполните матрицу (пункт b)\n");
        break;
      }
      status = read_int("Введите k: ", &value);
      if (status == EOF)
        goto done;
      if (status == 0)
        printf("Элементов выше %d: %zu\n", value,
               count_above(*matrix, rows, cols, value));
      break;
    case 'f':
      if (!filled)
      {
        printf("Сначала заполните матрицу (пункт b)\n");
        break;
      }
      if (last_negative(*matrix, rows, cols, &value) == 0)
        printf("Последний отрицательный элемент: %d\n", value);
      else
        printf("Отрицательных элементов в матрице нет\n");
      break;
    case 'g':
      goto done;
    default:
      printf("Неизвестный пункт\n");
      break;
    }
  }
done:
  return 0;
}
