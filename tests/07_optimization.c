#include <stdio.h>

/* Test 7: code that gives the optimizer something to do */

/* here the values come from parameters, so they can't be folded,
   but the algebra rules still apply */
int calc(int a, int b)
{
    int r;
    r = a * 1 + 0;              /* becomes r = a */
    r = r + b * 0;              /* b * 0 is 0, so r = r */
    r = r * 2;                  /* becomes r + r */
    if (1)                      /* always true, test is removed */
        r = r - 0;
    return r;
}

int main()
{
    int x, y, z, unused;
    int seconds;

    x = 4 * 5;                  /* constant folding: 20 */
    y = x + 10;                 /* constant propagation: 30 */
    z = y * 1 + 0;              /* algebraic simplification */
    seconds = 60 * 60 * 24;     /* folded to 86400 */
    unused = x * 100;           /* dead code, never read */

    if (2 > 3) {                /* branch that can never run */
        printf("this is never printed\n");
    }

    while (0) {                 /* loop that never runs */
        z = z + 1;
    }

    int k = z * 2;              /* strength reduction: z + z */
    printf("x = %d, y = %d, z = %d\n", x, y, z);
    printf("seconds in a day = %d\n", seconds);
    printf("k = %d\n", k);
    printf("calc(7, 9) = %d\n", calc(7, 9));
    return 0;
    printf("unreachable\n");    /* after return, removed */
}
