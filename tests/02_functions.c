#include <stdio.h>

/* Test 2: functions, parameters, recursion */

int factorial(int n)
{
    if (n <= 1)
        return 1;
    return n * factorial(n - 1);
}

int fib(int n)
{
    if (n < 2)
        return n;
    return fib(n - 1) + fib(n - 2);
}

int gcd(int a, int b)
{
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int power(int base, int exp)
{
    int result = 1;
    int i;
    for (i = 0; i < exp; i++)
        result = result * base;
    return result;
}

void print_line(int width)
{
    int i;
    for (i = 0; i < width; i++)
        printf("-");
    printf("\n");
}

int main()
{
    int i;
    print_line(30);
    for (i = 1; i <= 6; i++)
        printf("%d! = %d\n", i, factorial(i));
    print_line(30);
    printf("first 10 fibonacci numbers: ");
    for (i = 0; i < 10; i++)
        printf("%d ", fib(i));
    printf("\n");
    printf("gcd(84, 36) = %d\n", gcd(84, 36));
    printf("2 ^ 10 = %d\n", power(2, 10));
    print_line(30);
    return 0;
}
