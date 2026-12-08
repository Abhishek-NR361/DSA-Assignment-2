
#include <stdio.h>
#define N 12
#define S 3

int mem[N], top[S], boundary[S];

void display()
{
    printf("\nTop: ");
    for (int i = 0; i < S; i++)
        printf("%d ", top[i]);

    printf("\nBoundary: ");
    for (int i = 0; i < S; i++)
        printf("%d ", boundary[i]);

    printf("\nMemory: ");
    for (int i = 0; i < N; i++)
        printf("%d ", mem[i]);
    printf("\n");
}

void add(int i, int x)
{
    if (top[i] == boundary[i])
    {
        int j = i + 1;

        while (j < S && top[j] == boundary[j])
            j++;

        if (j == S)
        {
            printf("Memory full\n");
            return;
        }

        while (j > i)
        {
            for (int k = top[j]; k > boundary[j-1]; k--)
                mem[k+1] = mem[k];

            top[j]++;
            boundary[j-1]++;
            boundary[j]++;
            j--;
        }
    }

    mem[++top[i]] = x;
    display();
}

void delete(int i)
{
    if (top[i] < (i == 0 ? 0 : boundary[i-1] + 1))
    {
        printf("Stack empty\n");
        return;
    }

    printf("Deleted: %d\n", mem[top[i]--]);
    display();
}

int main()
{
    int i, ch, x;

    boundary[0] = 3;
    boundary[1] = 7;
    boundary[2] = 11;

    top[0] = -1;
    top[1] = 3;
    top[2] = 7;

    for (i = 0; i < S; i++)
        boundary[i]--;

    while (1)
    {
        printf("\n1.Push 2.Pop 3.Display 4.Exit\n");
        scanf("%d", &ch);

        if (ch == 1)
        {
            printf("Enter stack and value: ");
            scanf("%d%d", &i, &x);
            if (i >= 0 && i < S)
                add(i, x);
        }
        else if (ch == 2)
        {
            printf("Enter stack: ");
            scanf("%d", &i);
            if (i >= 0 && i < S)
                delete(i);
        }
        else if (ch == 3)
            display();
        else
            break;
    }
    return 0;
}

