
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

char *s;
int top = -1, capacity = 4;

int isp(char c)
{
    if(c=='(') return 0;
    if(c=='+' || c=='-') return 2;
    if(c=='*' || c=='/' || c=='%') return 4;
    return -1;
}

int icp(char c)
{
    if(c=='(') return 5;
    if(c=='+' || c=='-') return 1;
    if(c=='*' || c=='/' || c=='%') return 3;
    return 0;
}

void push(char c)
{
    if(top+1 == capacity)
    {
        int old = capacity;
        capacity *= 2;
        char *temp = realloc(s, capacity);

        if(temp == NULL)
        {
            printf("Memory allocation failed");
            exit(1);
        }

        s = temp;
        printf("Stack grew from %d to %d\n",old,capacity);
    }
    s[++top] = c;
}

char pop()
{
    return s[top--];
}

void display()
{
    int i;
    printf("Stack: ");
    for(i=0;i<=top;i++)
        printf("%c ",s[i]);
    printf("\n");
}

int main()
{
    char infix[100], postfix[100], c;
    int i,j=0, balance=0;
    int st[100], t=-1, a,b;

    s = malloc(capacity);

    printf("Enter infix expression: ");
    scanf("%99s",infix);

    // Check balanced parentheses
    for(i=0;infix[i];i++)
    {
        if(infix[i]=='(') balance++;
        if(infix[i]==')') balance--;
        if(balance<0) break;
    }

    if(balance!=0)
    {
        printf("Unbalanced parentheses");
        free(s);
        return 0;
    }

    printf("\nInfix to Postfix Conversion:\n");

    // Convert to postfix using ISP/ICP
    for(i=0;infix[i];i++)
    {
        c=infix[i];

        if(isdigit(c))
            postfix[j++]=c;

        else if(c=='(')
            push(c);

        else if(c==')')
        {
            while(top!=-1 && s[top]!='(')
                postfix[j++]=pop();
            pop();
        }
        else
        {
            while(top!=-1 && icp(c)<=isp(s[top]))
                postfix[j++]=pop();
            push(c);
        }

        printf("Token: %c  ",c);
        display();
    }

    while(top!=-1)
        postfix[j++]=pop();

    postfix[j]='\0';

    printf("\nPostfix Expression: %s\n",postfix);

    printf("\nPostfix Evaluation:\n");

    // Evaluate postfix
    for(i=0;postfix[i];i++)
    {
        c=postfix[i];

        if(isdigit(c))
            st[++t]=c-'0';

        else
        {
            b=st[t--];
            a=st[t--];

            switch(c)
            {
                case '+': st[++t]=a+b; break;
                case '-': st[++t]=a-b; break;
                case '*': st[++t]=a*b; break;
                case '/':
                    if(b==0)
                    {
                        printf("Division by zero");
                        free(s);
                        return 0;
                    }
                    st[++t]=a/b;
                    break;
                case '%':
                    if(b==0)
                    {
                        printf("Division by zero");
                        free(s);
                        return 0;
                    }
                    st[++t]=a%b;
            }
        }

        printf("Token: %c  Stack: ",c);
        for(j=0;j<=t;j++)
            printf("%d ",st[j]);
        printf("\n");
    }

    printf("\nResult = %d\n",st[t]);

    free(s);
    return 0;
}

