
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;

void insertFront(int x)
{
    struct node *p = malloc(sizeof(struct node));
    p->data = x;
    p->next = head;
    head = p;
}

void insertEnd(int x)
{
    struct node *p = malloc(sizeof(struct node));
    struct node *t = head;
    p->data = x;
    p->next = NULL;

    if (!head)
        head = p;
    else
    {
        while (t->next)
            t = t->next;
        t->next = p;
    }
}

void insertAfter(int key, int x)
{
    struct node *t = head;

    while (t && t->data != key)
        t = t->next;

    if (!t)
    {
        printf("Key not found\n");
        return;
    }

    struct node *p = malloc(sizeof(struct node));
    p->data = x;
    p->next = t->next;
    t->next = p;
}

void deleteKey(int x)
{
    struct node *t = head, *prev = NULL;

    while (t && t->data != x)
    {
        prev = t;
        t = t->next;
    }

    if (!t)
    {
        printf("Not found\n");
        return;
    }

    if (prev == NULL)
        head = t->next;
    else
        prev->next = t->next;

    free(t);
}

void search(int x)
{
    struct node *t = head;
    while (t)
    {
        if (t->data == x)
        {
            printf("Found\n");
            return;
        }
        t = t->next;
    }
    printf("Not found\n");
}

void display()
{
    struct node *t = head;
    while (t)
    {
        printf("%d -> ", t->data);
        t = t->next;
    }
    printf("NULL\n");
}

void length()
{
    int n = 0;
    struct node *t = head;
    while (t)
    {
        n++;
        t = t->next;
    }
    printf("Length = %d\n", n);
}

void invert()
{
    struct node *lead = NULL, *middle = head, *trail;

    while (middle)
    {
        trail = middle->next;
        middle->next = lead;
        lead = middle;
        middle = trail;
    }
    head = lead;
}

int main()
{
    int ch, x, key;

    while (1)
    {
        printf("\n1.Front 2.End 3.After 4.Delete");
        printf("\n5.Search 6.Display 7.Length 8.Invert 9.Exit\n");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                scanf("%d", &x);
                insertFront(x);
                break;
            case 2:
                scanf("%d", &x);
                insertEnd(x);
                break;
            case 3:
                scanf("%d%d", &key, &x);
                insertAfter(key, x);
                break;
            case 4:
                scanf("%d", &x);
                deleteKey(x);
                break;
            case 5:
                scanf("%d", &x);
                search(x);
                break;
            case 6: display(); break;
            case 7: length(); break;
            case 8: invert(); break;
            case 9: return 0;
            default: printf("Invalid choice\n");
        }
    }
}

