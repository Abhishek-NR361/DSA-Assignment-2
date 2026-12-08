
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *llink, *rlink;
};

struct node *head;

void initialize()
{
    head = malloc(sizeof(struct node));
    head->llink = head;
    head->rlink = head;
}

void dinsert(struct node *node, struct node *newnode)
{
    newnode->rlink = node->rlink;
    newnode->llink = node;
    node->rlink->llink = newnode;
    node->rlink = newnode;
}

void ddelete(struct node *node, struct node *deleted)
{
    if (deleted == head)
    {
        printf("Cannot delete head\n");
        return;
    }

    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;
    free(deleted);
}

void display()
{
    struct node *p = head->rlink;

    printf("Forward: ");
    while (p != head)
    {
        printf("%d ", p->data);
        p = p->rlink;
    }

    printf("\nBackward: ");
    p = head->llink;

    while (p != head)
    {
        printf("%d ", p->data);
        p = p->llink;
    }
    printf("\n");
}

void verify()
{
    struct node *p = head;

    do
    {
        if (p != p->llink->rlink ||
            p != p->rlink->llink)
        {
            printf("List invalid\n");
            return;
        }
        p = p->rlink;
    } while (p != head);

    printf("List valid\n");
}

int main()
{
    int ch, x;
    struct node *p, *q;

    initialize();

    while (1)
    {
        printf("\n1.Insert 2.Delete 3.Display 4.Verify 5.Exit\n");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &x);

                p = malloc(sizeof(struct node));
                p->data = x;
                dinsert(head->llink, p);
                break;

            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &x);

                q = head->rlink;
                while (q != head && q->data != x)
                    q = q->rlink;

                if (q == head)
                    printf("Not found\n");
                else
                    ddelete(head, q);
                break;

            case 3:
                display();
                break;

            case 4:
                verify();
                break;

            case 5:
                while (head->rlink != head)
                    ddelete(head, head->rlink);

                free(head);
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}

