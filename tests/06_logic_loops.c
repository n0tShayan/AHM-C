#include <stdio.h>

/* Test 6: && || ! (short circuit), for loops, break, continue */

int is_prime(int n)
{
    int d;
    if (n < 2)
        return 0;
    for (d = 2; d * d <= n; d++) {
        if (n % d == 0)
            return 0;
    }
    return 1;
}

int main()
{
    int i, count = 0;

    printf("primes below 40: ");
    for (i = 0; i < 40; i++) {
        if (!is_prime(i))
            continue;
        printf("%d ", i);
        count++;
    }
    printf("\ncount = %d\n", count);

    /* numbers divisible by 3 or 5 but not both */
    printf("3 or 5 but not 15: ");
    for (i = 1; i <= 20; i++) {
        if ((i % 3 == 0 || i % 5 == 0) && !(i % 15 == 0))
            printf("%d ", i);
    }
    printf("\n");

    /* break out of a while loop */
    i = 1;
    while (1) {
        if (i * i > 50)
            break;
        i++;
    }
    printf("first number whose square is above 50: %d\n", i);

    /* logical value stored in a variable */
    int a = 5, b = 0;
    int r1 = a && b;
    int r2 = a || b;
    int r3 = !b;
    printf("a&&b = %d, a||b = %d, !b = %d\n", r1, r2, r3);

    /* nested loops: small multiplication table */
    for (int x = 1; x <= 3; x++) {
        for (int y = 1; y <= 3; y++)
            printf("%d ", x * y);
        printf("\n");
    }
    return 0;
}
