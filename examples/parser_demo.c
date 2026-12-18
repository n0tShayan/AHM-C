int max(int a, int b)
{
    if (a > b)
        return a;
    else
        return b;
}

int main()
{
    int x = 3 + 4 * 2;
    printf("%d\n", max(x, 5));
    return 0;
}
