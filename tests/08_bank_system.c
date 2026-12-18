#include <stdio.h>

/*
 * Test 8: a bigger program that uses everything together.
 * A small bank: accounts are kept in parallel arrays, a struct holds the
 * running statistics, and a list of transactions is processed in a loop.
 */

struct Stats {
    int deposits;
    int withdrawals;
    int rejected;
    float total_interest;
};

int balance[5];
int tx_account[10];
int tx_amount[10];
struct Stats stats;

void open_accounts()
{
    int i;
    for (i = 0; i < 5; i++)
        balance[i] = 1000 * (i + 1);
}

void load_transactions()
{
    /* positive = deposit, negative = withdraw */
    tx_account[0] = 0; tx_amount[0] = 500;
    tx_account[1] = 1; tx_amount[1] = -2500;
    tx_account[2] = 2; tx_amount[2] = -1000;
    tx_account[3] = 4; tx_amount[3] = 250;
    tx_account[4] = 3; tx_amount[4] = -4500;
    tx_account[5] = 0; tx_amount[5] = -300;
    tx_account[6] = 7; tx_amount[6] = 100;     /* bad account number */
    tx_account[7] = 2; tx_amount[7] = 750;
    tx_account[8] = 1; tx_amount[8] = 1000;
    tx_account[9] = 4; tx_amount[9] = -5000;
}

int apply(int acc, int amount)
{
    if (acc < 0 || acc >= 5)
        return 0;
    if (amount < 0 && balance[acc] + amount < 0)
        return 0;
    balance[acc] += amount;
    if (amount > 0)
        stats.deposits++;
    else
        stats.withdrawals++;
    return 1;
}

float interest(int amount, float rate)
{
    return amount * rate / 100;
}

int richest()
{
    int i, best = 0;
    for (i = 1; i < 5; i++) {
        if (balance[i] > balance[best])
            best = i;
    }
    return best;
}

int main()
{
    int i, ok;
    float extra;

    stats.deposits = 0;
    stats.withdrawals = 0;
    stats.rejected = 0;
    stats.total_interest = 0;

    open_accounts();
    load_transactions();

    for (i = 0; i < 10; i++) {
        ok = apply(tx_account[i], tx_amount[i]);
        if (!ok) {
            stats.rejected++;
            printf("transaction %d rejected\n", i);
        }
    }

    for (i = 0; i < 5; i++) {
        extra = interest(balance[i], 2.5);
        stats.total_interest += extra;
        printf("account %d: balance %d, interest %.2f\n", i, balance[i], extra);
    }

    printf("deposits %d, withdrawals %d, rejected %d\n",
           stats.deposits, stats.withdrawals, stats.rejected);
    printf("total interest paid: %.2f\n", stats.total_interest);
    printf("richest account: %d\n", richest());
    return 0;
}
