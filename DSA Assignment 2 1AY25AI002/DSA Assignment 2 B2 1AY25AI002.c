
#include <stdio.h>
#include <stdlib.h>

struct Job
{
    int id;
    char name[30];
};

struct Job *q;
int front = 0, rear = -1;
int size = 0, capacity = 4;

void resize()
{
    struct Job *temp =
        malloc(capacity * 2 * sizeof(struct Job));

    for (int i = 0; i < size; i++)
        temp[i] = q[(front + i) % capacity];

    capacity *= 2;
    free(q);
    q = temp;
    front = 0;
    rear = size - 1;

    printf("Queue resized to %d\n", capacity);
}

void add()
{
    if (size == capacity)
        resize();

    printf("Enter job ID and name: ");
    scanf("%d %29s", &q[0].id, q[0].name);

    rear = (rear + 1) % capacity;
    printf("Enter job ID and name: ");
    scanf("%d %29s", &q[rear].id, q[rear].name);

    size++;
}

void process()
{
    if (size == 0)
    {
        printf("Queue empty\n");
        return;
    }

    printf("Processed: %d %s\n",
           q[front].id, q[front].name);

    front = (front + 1) % capacity;
    size--;

    if (size == 0)
    {
        front = 0;
        rear = -1;
    }
}

void display()
{
    if (size == 0)
    {
        printf("Queue empty\n");
        return;
    }

    for (int i = 0; i < size; i++)
    {
        int k = (front + i) % capacity;
        printf("%d %s\n", q[k].id, q[k].name);
    }
}

int main()
{
    int ch;
    q = malloc(capacity * sizeof(struct Job));

    while (1)
    {
        printf("\n1.Add 2.Process 3.Display 4.Status 5.Exit\n");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1: add(); break;
            case 2: process(); break;
            case 3: display(); break;
            case 4:
                printf("Front=%d Rear=%d Capacity=%d\n",
                       front, rear, capacity);
                break;
            case 5:
                free(q);
                return 0;
            default: printf("Invalid choice\n");
        }
    }
}

