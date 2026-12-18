#include <stdio.h>

/* Test 1: variables, arithmetic, if-else and while */

int main()
{
    int a = 10;
    int b = 3;
    int sum, diff, prod, quot, rem;

    sum = a + b;
    diff = a - b;
    prod = a * b;
    quot = a / b;
    rem = a % b;

    printf("a = %d, b = %d\n", a, b);
    printf("sum = %d, diff = %d, prod = %d\n", sum, diff, prod);
    printf("quot = %d, rem = %d\n", quot, rem);

    if (sum > 12) {
        printf("sum is greater than 12\n");
    } else {
        printf("sum is not greater than 12\n");
    }

    /* count down using while */
    int n = 5;
    while (n > 0) {
        printf("%d ", n);
        n--;
    }
    printf("\n");

    /* precedence check: should be 14 and 20 */
    printf("2 + 3 * 4 = %d\n", 2 + 3 * 4);
    printf("(2 + 3) * 4 = %d\n", (2 + 3) * 4);
    printf("-a + 25 = %d\n", -a + 25);
    return 0;
}
