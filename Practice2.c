#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Задание 7

// int main(void)
// {
//     const char *inname = "C:\\Users\\sergs\\Desktop\\Sys\\practice\\buffer\\f.txt";
//     const char *outname = "C:\\Users\\sergs\\Desktop\\Sys\\practice\\buffer\\newf.txt";
//     FILE *fin = fopen(inname, "rb");
//     if (!fin)
//     {
//         perror(inname);
//         return EXIT_FAILURE;
//     }
//     FILE *fout = fopen(outname, "wb");
//     if (!fout)
//     {
//         perror(outname);
//         fclose(fin);
//         return EXIT_FAILURE;
//     }

//     int ch;
//     while ((ch = fgetc(fin)) != EOF)
//     {
//         unsigned char uc = (unsigned char)ch;
//         if (isupper(uc))
//             uc = (unsigned char)tolower(uc);
//         if (fputc(uc, fout) == EOF)
//         {
//             perror("write error");
//             fclose(fin);
//             fclose(fout);
//             return EXIT_FAILURE;
//         }
//     }

//     if (ferror(fin))
//     {
//         perror("read error");
//         fclose(fin);
//         fclose(fout);
//         return EXIT_FAILURE;
//     }

//     fclose(fin);
//     fclose(fout);
//     return EXIT_SUCCESS;
// }

// Задание 8

// int main(void)
// {
//     const char *fname = "C:\\Users\\sergs\\Desktop\\Sys\\buffer\\buffer.txt"; // имя файла
//     FILE *f = fopen(fname, "rb");
//     if (!f)
//         return 1;

//     // прочитать полностью в память (упрощённо)
//     fseek(f, 0, SEEK_END);
//     long size = ftell(f);
//     fseek(f, 0, SEEK_SET);
//     char *buf = malloc(size + 1);
//     if (!buf)
//     {
//         fclose(f);
//         return 1;
//     }
//     fread(buf, 1, size, f);
//     buf[size] = '\0';
//     fclose(f);

//     // найти первую и вторую строки
//     char *p = buf;
//     char *line1 = p;
//     char *nl1 = strchr(p, '\n');
//     if (!nl1)
//     {
//         free(buf);
//         return 1;
//     } // меньше одной строки
//     nl1++; // начало второй строки
//     char *line2 = nl1;
//     char *nl2 = strchr(line2, '\n');

//     printf("1 %s\n", nl1);
//     printf("2 %s", nl2);

//     // подготовить новый буфер: заменяем первую строку на вторую
//     FILE *out = fopen(fname, "w");
//     if (!out)
//     {
//         free(buf);
//         return 1;
//     }

//     if (nl2)
//     {
//         fwrite(line2, 1, (size_t)(nl2 - line2 + 1), out);
//         fwrite(line2, 1, (nl2 - line2 + 1), out);
//     }
//     else
//     {
//         fputs(line2, out);
//         fputc('\n', out);
//     }

//     fclose(out);
//     free(buf);
//     return 0;
// }

// Задание 9

// static int char_cmp(const void *a, const void *b)
// {
//     unsigned char ca = *(const unsigned char *)a;
//     unsigned char cb = *(const unsigned char *)b;
//     return (ca > cb) - (ca < cb);
// }

// FILE *openFileForRead(const char *path)
// {
//     FILE *f = fopen(path, "r");
//     if (!f)
//         perror("fopen for read");
//     return f;
// }

// FILE *openFileForWrite(const char *path)
// {
//     FILE *f = fopen(path, "w");
//     if (!f)
//         perror("fopen for write");
//     return f;
// }

// int closeFile(FILE *f)
// {
//     if (!f)
//         return 0;
//     if (fclose(f) != 0)
//     {
//         perror("fclose");
//         return -1;
//     }
//     return 0;
// }

// char *readFileToBuffer(FILE *f, size_t *out_size)
// {
//     if (!f || !out_size)
//         return NULL;

//     if (fseek(f, 0, SEEK_END) != 0)
//     {
//         perror("fseek");
//         return NULL;
//     }
//     long sz = ftell(f);
//     if (sz < 0)
//     {
//         perror("ftell");
//         return NULL;
//     }
//     rewind(f);

//     char *buf = malloc((size_t)sz + 1);
//     if (!buf)
//     {
//         perror("malloc");
//         return NULL;
//     }

//     size_t read = fread(buf, 1, (size_t)sz, f);
//     if (read != (size_t)sz && ferror(f))
//     {
//         perror("fread");
//         free(buf);
//         return NULL;
//     }
//     buf[read] = '\0';
//     *out_size = read;
//     return buf;
// }

// void sort_buffer_chars(char *buf, size_t n)
// {
//     if (!buf || n < 2)
//         return;
//     qsort(buf, n, sizeof(char), char_cmp);
// }

// int main(void)
// {
//     const char *path = "C:\\Users\\sergs\\Desktop\\Sys\\practice\\buffer\\buffer.txt";
//     FILE *fr = openFileForRead(path);
//     if (!fr)
//         return 1;

//     size_t n;
//     char *buf = readFileToBuffer(fr, &n);
//     closeFile(fr);
//     if (!buf)
//         return 1;

//     sort_buffer_chars(buf, n);

//     FILE *fw = openFileForWrite(path);
//     if (!fw)
//     {
//         free(buf);
//         return 1;
//     }

//     if (n > 0)
//     {
//         size_t written = fwrite(buf, 1, n, fw);
//         if (written != n)
//         {
//             perror("fwrite");
//             free(buf);
//             closeFile(fw);
//             return 1;
//         }
//     }

//     closeFile(fw);
//     free(buf);
//     return 0;
// }

// Задание 10

// int main()
// {
//     const char *infile = "C:\\Users\\sergs\\Desktop\\Sys\\buffer\\f.txt";
//     const char *outfile = "C:\\Users\\sergs\\Desktop\\Sys\\buffer\\newf.txt";

//     FILE *fin = fopen(infile, "r");
//     if (!fin)
//     {
//         perror("fopen in");
//         return 1;
//     }
//     FILE *fout = fopen(outfile, "w");
//     if (!fout)
//     {
//         perror("fopen out");
//         fclose(fin);
//         return 1;
//     }

//     long x;
//     while (fscanf(fin, "%ld", &x) == 1)
//     {
//         if (x < 0)
//             x = 0;
//         fprintf(fout, "%ld ", x);
//     }

//     fclose(fin);
//     fclose(fout);
//     return 0;
// }

// Задание 11

int main()
{
    const char *fname = "C:\\Users\\sergs\\Desktop\\Sys\\buffer\\buffer.txt";
    FILE *f = fopen(fname, "r");
    if (!f)
    {
        perror("fopen");
        return 1;
    }

    long long a[10000];
    size_t cnt = 0;
    while (cnt < sizeof(a) / sizeof(a[0]) && fscanf(f, "%lld", &a[cnt]) == 1)
        cnt++;
    fclose(f);

    if (cnt < 2)
    {
        fprintf(stderr, "В файле должно быть как минимум 2 числа Фибоначчи\n");
        return 1;
    }

    printf("В файле %zu чисел Фибоначчи\n", cnt);
    int n;
    printf("Сколько чисел дописать? ");
    if (scanf("%d", &n) != 1 || n <= 0)
        return 0;

    FILE *fa = fopen(fname, "a");
    if (!fa)
    {
        perror("fopen append");
        return 1;
    }

    long long x1 = a[cnt - 2];
    long long x2 = a[cnt - 1];
    for (int i = 0; i < n; i++)
    {
        long long next = x1 + x2;
        fprintf(fa, " %lld", next);
        x1 = x2;
        x2 = next;
    }

    fclose(fa);
    return 0;
}