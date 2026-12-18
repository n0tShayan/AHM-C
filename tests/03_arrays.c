#include <stdio.h>

/* Test 3: arrays (global and local), bubble sort, linear search */

int data[8];
int size = 8;

void fill()
{
    data[0] = 42; data[1] = 7;  data[2] = 19; data[3] = 3;
    data[4] = 88; data[5] = 25; data[6] = 1;  data[7] = 60;
}

void show()
{
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", data[i]);
    printf("\n");
}

void bubble_sort()
{
    int i, j, tmp;
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - 1 - i; j++) {
            if (data[j] > data[j + 1]) {
                tmp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = tmp;
            }
        }
    }
}

int search(int key)
{
    int i;
    for (i = 0; i < size; i++) {
        if (data[i] == key)
            return i;
    }
    return -1;
}

int main()
{
    int squares[5];
    int i, total = 0;

    fill();
    printf("before sort: ");
    show();
    bubble_sort();
    printf("after sort:  ");
    show();
    printf("position of 25: %d\n", search(25));
    printf("position of 99: %d\n", search(99));

    for (i = 0; i < 5; i++)
        squares[i] = i * i;
    for (i = 0; i < 5; i++)
        total += squares[i];
    printf("sum of squares 0..4 = %d\n", total);
    return 0;
}
