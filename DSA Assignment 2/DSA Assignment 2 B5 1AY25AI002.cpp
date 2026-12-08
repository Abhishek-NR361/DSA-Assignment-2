
#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int tag;
    union
    {
        struct
        {
            int row, col, value;
        } entry;
        struct node *next;
    } u;
    struct node *right, *down;
} Node;

int main()
{
    int r, c, terms, i, j, v, count = 0;
    Node **hd, **rt, **ct, *p;

    printf("Enter rows, columns and terms: ");
    scanf("%d%d%d", &r, &c, &terms);

    int n = r > c ? r : c;

    hd = malloc(n * sizeof(Node *));
    rt = calloc(r, sizeof(Node *));
    ct = calloc(c, sizeof(Node *));

    for (i = 0; i < n; i++)
    {
        hd[i] = calloc(1, sizeof(Node));
        hd[i]->tag = 0;
        hd[i]->right = hd[i];
        hd[i]->down = hd[i];
        count++;
    }

    for (i = 0; i < terms; i++)
    {
        printf("Enter row, column and value: ");
        scanf("%d%d%d", &i, &j, &v);

        p = calloc(1, sizeof(Node));
        p->tag = 1;
        p->u.entry.row = i;
        p->u.entry.col = j;
        p->u.entry.value = v;
        count++;

        if (!rt[i])
            hd[i]->right = p;
        else
            rt[i]->right = p;

        p->right = hd[i];
        rt[i] = p;

        if (!ct[j])
            hd[j]->down = p;
        else
            ct[j]->down = p;

        p->down = hd[j];
        ct[j] = p;
    }

    printf("\nSparse Matrix:\n");

    for (i = 0; i < r; i++)
    {
        p = hd[i]->right;

        for (j = 0; j < c; j++)
        {
            if (p != hd[i] && p->u.entry.col == j)
            {
                printf("%4d", p->u.entry.value);
                p = p->right;
            }
            else
                printf("%4d", 0);
        }
        printf("\n");
    }

    printf("\nColumn sums:\n");

    for (j = 0; j < c; j++)
    {
        int sum = 0;
        p = hd[j]->down;

        while (p != hd[j])
        {
            sum += p->u.entry.value;
            p = p->down;
        }

        printf("Column %d = %d\n", j, sum);
    }

    printf("Total nodes = %d\n", count);
    printf("Expected nodes = %d\n", n + terms + 1);

    return 0;
}

