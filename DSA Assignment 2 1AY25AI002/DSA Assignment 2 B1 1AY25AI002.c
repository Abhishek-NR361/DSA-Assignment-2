
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

char *s;
int top = -1, cap = 4;

void push(char x)
{
    if (top == cap - 1)
    {
        cap *= 2;
        s = realloc(s, cap * sizeof(char));
        printf("Stack grew to %d\n", cap);
    }
    s[++top] = x;
}

char pop()
{
    return s[top--];
}

int isp(char x)
{
    if (x == '+' || x == '-') return 1;
    if (x == '*' || x == '/' || x == '%') return 2;
    return 0;
}

void show()
{
    for (int i = 0; i <= top; i++)
        printf("%c ", s[i]);
    printf("\n");
}

int main()
{
    char in[100], post[100], x;
    int j = 0, i, a, b, v[100], t = -1;

    s = malloc(cap * sizeof(char));

    printf("Enter infix: ");
    scanf("%99s", in);

    for (i = 0; in[i]; i++)
    {
        x = in[i];

        if (isdigit(x))
            post[j++] = x;

        else if (x == '(')
            push(x);

        else if (x == ')')
        {
            while (top >= 0 && s[top] != '(')
                post[j++] = pop();

            if (top < 0)
            {
                printf("Unbalanced expression\n");
                free(s);
                return 0;
            }
            pop();
        }
        else if (x == '+' || x == '-' || x == '*' ||
                 x == '/' || x == '%')
        {
            while (top >= 0 && s[top] != '(' &&
                   isp(s[top]) >= isp(x))
                post[j++] = pop();

            push(x);
        }
        else
        {
            printf("Invalid expression\n");
            free(s);
            return 0;
        }

        printf("After %c: ", x);
        show();
    }

    while (top >= 0)
    {
        if (s[top] == '(')
        {
            printf("Unbalanced expression\n");
            free(s);
            return 0;
        }
        post[j++] = pop();
    }

    post[j] = '\0';

    printf("\nPostfix: %s\n", post);

    for (i = 0; post[i]; i++)
    {
        x = post[i];

        if (isdigit(x))
            v[++t] = x - '0';
        else
        {
            b = v[t--];
            a = v[t--];

            switch (x)
            {
                case '+': v[++t] = a + b; break;
                case '-': v[++t] = a - b; break;
                case '*': v[++t] = a * b; break;
                case '/':
                    if (b == 0) {
                        printf("Division by zero\n");
                        free(s);
                        return 0;
                    }
                    v[++t] = a / b;
                    break;
                case '%':
                    if (b == 0) {
                        printf("Modulo by zero\n");
                        free(s);
                        return 0;
                    }
                    v[++t] = a % b;
            }
        }

        printf("After %c: ", x);
        for (int k = 0; k <= t; k++)
            printf("%d ", v[k]);
        printf("\n");
    }

    printf("Result: %d\n", v[t]);

    free(s);
    return 0;
}

