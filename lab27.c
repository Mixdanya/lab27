#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>

long long power_of_two(int n);
long long power_of_two_trace(int n, int depth);
int sum_digits(int n);
int prod_digits(int n);
int reverse_num(int n, int acc);
int sum_pairs(int n);
int comb(int n, int k);
int sum_squares(int n);
int arith_sum(int n);
void print_base(int n, int base);
int ways(int n);
int check_brackets_rec(const char* s, int idx, int balance);
long long paths(int n, int m);
int task1();
int task2();
int dz();

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    task1();
    task2();
    dz();
    return 0;
}

long long power_of_two(int n)
{
    if (n < 0) return -1;
    if (n == 0) return 1;
    return 2LL * power_of_two(n - 1);
}

long long power_of_two_trace(int n, int depth)
{
    int i;
    long long res;
    for (i = 0; i < depth; i++) printf("  ");
    printf("-> power_of_two(%d)\n", n);
    if (n == 0)
    {
        for (i = 0; i < depth; i++) printf("  ");
        printf("<- 1\n");
        return 1;
    }
    res = 2LL * power_of_two_trace(n - 1, depth + 1);
    for (i = 0; i < depth; i++) printf("  ");
    printf("<- %lld\n", res);
    return res;
}

int sum_digits(int n)
{
    if (n < 0) n = -n;
    if (n == 0) return 0;
    return (n % 10) + sum_digits(n / 10);
}

int prod_digits(int n)
{
    if (n < 0) n = -n;
    if (n < 10) return n;
    return (n % 10) * prod_digits(n / 10);
}

int reverse_num(int n, int acc)
{
    if (n == 0) return acc;
    return reverse_num(n / 10, acc * 10 + n % 10);
}

int sum_pairs(int n)
{
    if (n <= 1) return 0;
    return (n - 1) * n + sum_pairs(n - 1);
}

int comb(int n, int k)
{
    if (k == 0 || k == n) return 1;
    if (k < 0 || k > n) return 0;
    return comb(n - 1, k - 1) + comb(n - 1, k);
}

int sum_squares(int n)
{
    if (n <= 0) return 0;
    return n * n + sum_squares(n - 1);
}

int arith_sum(int n)
{
    if (n <= 0) return 0;
    return n + arith_sum(n - 1);
}

void print_base(int n, int base)
{
    const char digits[] = "0123456789ABCDEF";
    if (n >= base)
        print_base(n / base, base);
    putchar(digits[n % base]);
}

int ways(int n)
{
    if (n < 0) return 0;
    if (n == 0) return 1;
    return ways(n - 1) + ways(n - 2) + ways(n - 3);
}

int check_brackets_rec(const char* s, int idx, int balance)
{
    if (balance < 0) return 0;
    if (s[idx] == '\0') return (balance == 0);
    if (s[idx] == '(') return check_brackets_rec(s, idx + 1, balance + 1);
    if (s[idx] == ')') return check_brackets_rec(s, idx + 1, balance - 1);
    return check_brackets_rec(s, idx + 1, balance);
}

long long paths(int n, int m)
{
    if (n == 0 || m == 0) return 1;
    return paths(n - 1, m) + paths(n, m - 1);
}

int task1()
{
    int tests[4] = { 0, 1, 5, 10 };
    int i;
    printf("\nЗадание 1 (2^n рекурсивно)\n");
    for (i = 0; i < 4; i++)
    {
        printf("2^%d = %lld\n", tests[i], power_of_two(tests[i]));
    }
    printf("Трассировка для n = 3:\n");
    power_of_two_trace(3, 0);
    return 0;
}

int task2()
{
    int num = 12321, rev;
    printf("\nЗадание 2 (естественная рекурсия)\n");
    printf("Число: %d\n", num);
    printf("Сумма цифр: %d\n", sum_digits(num));
    printf("Произведение цифр: %d\n", prod_digits(num));
    rev = reverse_num(num, 0);
    printf("Реверс: %d (палиндром: %s)\n", rev, (num == rev) ? "да" : "нет");
    printf("255 в 16-ричной: ");
    print_base(255, 16);
    printf("\n1*2 + 2*3 + 3*4 + 4*5 = %d\n", sum_pairs(5));
    printf("C(5, 2) = %d\n", comb(5, 2));
    printf("Сумма квадратов 1..5: %d\n", sum_squares(5));
    printf("Арифметическая прогрессия S(5) = %d\n", arith_sum(5));
    return 0;
}

int dz()
{
    int n, m, c;
    char expr[128];
    printf("\nЗадание 3 / ДЗ\n");
    printf("1. Подъём по лестнице. Введите N (0..15): ");
    if (scanf("%d", &n) == 1 && n >= 0 && n <= 15)
        printf("Количество способов: %d\n", ways(n));

    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
    printf("2. Проверка скобок. Введите строку: ");
    if (fgets(expr, (int)sizeof(expr), stdin) != NULL)
    {
        expr[strcspn(expr, "\r\n")] = '\0';
        printf("%s\n", check_brackets_rec(expr, 0, 0) ? "YES" : "NO");
    }

    printf("3. Пути в решётке. Введите N и M: ");
    if (scanf("%d %d", &n, &m) == 2 && n >= 0 && m >= 0)
        printf("Количество путей: %lld\n", paths(n, m));
    return 0;
}
