int arr[5];

int main()
{
    int i = 0, sum = 0;
    while (i < 5 && sum < 100) {
        arr[i] = i * 10;
        sum = sum + arr[i];
        i++;
    }
    if (sum > 50 || i == 5)
        printf("sum = %d\n", sum);
    return 0;
}
