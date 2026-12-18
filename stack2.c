
#include <stdio.h>
#include <ctype.h>

char stack[100];
int top = -1;

void push(char ch) {
    stack[++top] = ch;
}

char pop() {
    return stack[top--];
}

int precedence(char ch) {
    if (ch == '^')
        return 3;
    else if (ch == '*' || ch == '/')
        return 2;
    else if (ch == '+' || ch == '-')
        return 1;
    return 0;
}

int main() {
    char infix[100], ch;
    int i;

    printf("Enter infix expression: ");
    scanf("%s", infix);

    printf("Postfix expression: ");

    for (i = 0; infix[i] != '\0'; i++) {
        ch = infix[i];

        if (isalnum(ch)) {
            printf("%c", ch);
        }
        else if (ch == '(') {
            push(ch);
        }
        else if (ch == ')') {
            while (top != -1 && stack[top] != '(') {
                printf("%c", pop());
            }
            if (top != -1)
                pop();
        }
        else {
            while (top != -1 && stack[top] != '(' &&
                   (precedence(stack[top]) > precedence(ch) ||
                   (precedence(stack[top]) == precedence(ch) && ch != '^'))) {
                printf("%c", pop());
            }
            push(ch);
        }
    }

    while (top != -1) {
        printf("%c", pop());
    }

    return 0;
}
