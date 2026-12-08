
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node
{
    char data;
    struct node *next;
};

struct node *push(struct node *top, char x)
{
    struct node *p = malloc(sizeof(struct node));
    p->data = x;
    p->next = top;
    return p;
}

struct node *pop(struct node **top)
{
    struct node *p = *top;
    *top = p->next;
    return p;
}

int main()
{
    struct node *top = NULL, *front = NULL, *rear = NULL;
    struct node *p;
    char word[100];
    int flag = 1;

    printf("Enter word: ");
    scanf("%99s", word);

    for (int i = 0; word[i]; i++)
    {
        top = push(top, word[i]);

        p = malloc(sizeof(struct node));
        p->data = word[i];
        p->next = NULL;

        if (!front)
            front = rear = p;
        else
        {
            rear->next = p;
            rear = p;
        }
    }

    while (top && front)
    {
        p = pop(&top);

        if (p->data != front->data)
            flag = 0;

        front = front->next;
        free(p);
    }

    while (front)
    {
        p = front;
        front = front->next;
        free(p);
    }

    printf(flag ? "Palindrome\n" : "Not palindrome\n");
    return 0;
}

