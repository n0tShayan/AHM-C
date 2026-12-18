#include <stdio.h>

/* Test 5: int / float mixing, implicit coercion and casts */

float average(int a, int b, int c)
{
    return (a + b + c) / 3.0;
}

float area(float r)
{
    float pi = 3.14159;
    return pi * r * r;
}

int main()
{
    int i = 7;
    float f = 2.5;
    float g;
    int k;

    g = i + f;              /* i is converted to float */
    printf("7 + 2.5 = %.2f\n", g);

    g = i / 2;              /* int division first, then converted */
    printf("7 / 2 (int division) = %.2f\n", g);

    g = (float) i / 2;      /* cast makes it a float division */
    printf("(float) 7 / 2 = %.2f\n", g);

    k = (int) (f * 3);      /* 7.5 cut to 7 */
    printf("(int) (2.5 * 3) = %d\n", k);

    printf("average(4, 5, 7) = %.2f\n", average(4, 5, 7));
    printf("area(2) = %.2f\n", area(2));

    if (f < i)
        printf("2.5 < 7 is true\n");
    return 0;
}
