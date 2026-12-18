#include <stdio.h>

/* Test 4: structs with int and float members */

struct Point {
    int x;
    int y;
};

struct Student {
    int roll;
    float marks;
    float gpa;
};

struct Point origin;

int dist2(int x1, int y1, int x2, int y2)
{
    int dx = x2 - x1;
    int dy = y2 - y1;
    return dx * dx + dy * dy;
}

float to_gpa(float marks)
{
    if (marks >= 85.0)
        return 4.0;
    if (marks >= 70.0)
        return 3.0;
    if (marks >= 55.0)
        return 2.0;
    return 1.0;
}

int main()
{
    struct Point p;
    struct Student s;

    origin.x = 0;
    origin.y = 0;
    p.x = 3;
    p.y = 4;
    printf("p = (%d, %d)\n", p.x, p.y);
    printf("squared distance from origin = %d\n", dist2(origin.x, origin.y, p.x, p.y));

    p.x += 2;
    p.y = p.y * 2;
    printf("moved p = (%d, %d)\n", p.x, p.y);

    s.roll = 2023629;
    s.marks = 78.5;
    s.gpa = to_gpa(s.marks);
    printf("roll %d: marks %.1f, gpa %.1f\n", s.roll, s.marks, s.gpa);
    return 0;
}
