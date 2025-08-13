#include <stdio.h>
#include <string.h>
#include <ctype.h>

char st[100]; int top = -1;

int prec(char c) {
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/') return 2;
    if (c == '^') return 3;
    return 0;
}

void reverse(char *s) {
    int i = 0, j = strlen(s) - 1;
    while (i < j) {
        char t = s[i];
        s[i] = s[j];
        s[j] = t;
        i++; j--;
    }
}

void convert(char *exp, char *out) {
    int k = 0;
    top = -1;
    for (int i = 0; exp[i]; i++) {
        char c = exp[i];
        if (isalnum(c)) {
            out[k++] = c;
        }
        else if (c == '(') {
            st[++top] = c;
        }
        else if (c == ')') {
            while (st[top] != '(') out[k++] = st[top--];
            top--;
        }
        else {
            while (top != -1 && prec(st[top]) >= prec(c))
                out[k++] = st[top--];
            st[++top] = c;
        }
    }
    while (top != -1) out[k++] = st[top--];
    out[k] = '\0';
}

int main() {
    char exp[100], out[100];
    int ch;
    printf("Enter infix: ");
    scanf("%s", exp);
    printf("1. Postfix: \n 2. Prefix: ");
    scanf("%d", &ch);

    if (ch == 1) {
        convert(exp, out);
        printf("%s", out);
    }
    else if (ch == 2) {
        reverse(exp);
        for (int i = 0; exp[i]; i++) {
            if (exp[i] == '(') exp[i] = ')';
            else if (exp[i] == ')') exp[i] = '(';
        }
        convert(exp, out);
        reverse(out);
        printf("%s", out);
    }
    else {
        printf("Invalid choice");
    }
    return 0;
}
