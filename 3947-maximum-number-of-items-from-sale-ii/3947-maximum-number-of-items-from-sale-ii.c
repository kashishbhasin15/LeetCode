
#include <stdlib.h>

typedef struct {
    int factor;
    int price;
} Item;

int compare(const void *a, const void *b)
{
    Item *x = (Item *)a;
    Item *y = (Item *)b;

    return (x->price > y->price) - (x->price < y->price);
}

int maximumSaleItems(int** items, int itemsSize, int* itemsColSize, int budget)
{
    int n = itemsSize;
    int freq[n + 1];
    int gain[n + 1];

    for (int i = 0; i <= n; i++)
    {
        freq[i] = 0;
        gain[i] = 0;
    }

    Item arr[n];

    int minPrice = 1000000000;

    for (int i = 0; i < n; i++)
    {
        int f = items[i][0];
        int p = items[i][1];

        freq[f]++;
        arr[i].factor = f;
        arr[i].price = p;

        if (p < minPrice)
        {
            minPrice = p;
        }
    }

    // Count how many items each factor can unlock
    for (int i = 1; i <= n; i++)
    {
        for (int j = i; j <= n; j += i)
        {
            gain[i] += freq[j];
        }

        gain[i]--;
    }

    // Sort items by price
    qsort(arr, n, sizeof(Item), compare);

    long long remaining = budget;
    long long ans = 0;

    // Buy items that provide two copies per purchase
    for (int i = 0; i < n; i++)
    {
        int f = arr[i].factor;
        int p = arr[i].price;

        if (p >= 2LL * minPrice)
        {
            break;
        }

        if (gain[f] == 0)
        {
            continue;
        }

        long long take = remaining / p;

        if (take > gain[f])
        {
            take = gain[f];
        }

        ans += take * 2;
        remaining -= take * p;
    }

    // Spend leftover budget on the cheapest item
    ans += remaining / minPrice;

    return (int)ans;
}
