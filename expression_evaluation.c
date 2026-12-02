#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX 100

/* ---------- Character stack (used for conversion) ---------- */
char cstack[MAX];
int ctop = -1;

void cpush(char c) { cstack[++ctop] = c; }
char cpop()        { return cstack[ctop--]; }
char cpeek()       { return cstack[ctop]; }
int  cempty()      { return ctop == -1; }

/* ---------- Integer stack (used for evaluation) ---------- */
int istack[MAX];
int itop = -1;

void ipush(int x) { istack[++itop] = x; }
int  ipop()       { return istack[itop--]; }

/* ---------- Operator precedence ---------- */
int prec(char op) {
    switch (op) {
        case '^': return 3;
        case '*':
        case '/': return 2;
        case '+':
        case '-': return 1;
    }
    return 0; /* '(' */
}

/* ---------- Infix -> Postfix ---------- */
void infixToPostfix(char infix[], char postfix[]) {
    int i, k = 0;
    ctop = -1;

    for (i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];

        if (isspace(c)) continue;

        if (isalnum(c)) {                 /* operand */
            postfix[k++] = c;
        } else if (c == '(') {
            cpush(c);
        } else if (c == ')') {
            while (!cempty() && cpeek() != '(')
                postfix[k++] = cpop();
            if (!cempty()) cpop();        /* remove '(' */
        } else {                          /* operator */
            while (!cempty() &&
                   (prec(cpeek()) > prec(c) ||
                   (prec(cpeek()) == prec(c) && c != '^')))
                postfix[k++] = cpop();
            cpush(c);
        }
    }
    while (!cempty())
        postfix[k++] = cpop();

    postfix[k] = '\0';
}

/* ---------- Infix -> Prefix ----------
 * Steps: reverse infix, swap '(' and ')', convert to postfix
 * (with adjusted associativity), then reverse the result.
 */
void reverseStr(char s[]) {
    int i, j = strlen(s) - 1;
    for (i = 0; i < j; i++, j--) {
        char t = s[i];
        s[i] = s[j];
        s[j] = t;
    }
}

void infixToPrefix(char infix[], char prefix[]) {
    char rev[MAX];
    int i, k = 0;

    strcpy(rev, infix);
    reverseStr(rev);

    for (i = 0; rev[i] != '\0'; i++) {     /* swap brackets */
        if (rev[i] == '(') rev[i] = ')';
        else if (rev[i] == ')') rev[i] = '(';
    }

    ctop = -1;
    for (i = 0; rev[i] != '\0'; i++) {
        char c = rev[i];

        if (isspace(c)) continue;

        if (isalnum(c)) {
            prefix[k++] = c;
        } else if (c == '(') {
            cpush(c);
        } else if (c == ')') {
            while (!cempty() && cpeek() != '(')
                prefix[k++] = cpop();
            if (!cempty()) cpop();
        } else {
            /* '^' pops on equal precedence, other operators do not */
            while (!cempty() &&
                   (prec(cpeek()) > prec(c) ||
                   (prec(cpeek()) == prec(c) && c == '^')))
                prefix[k++] = cpop();
            cpush(c);
        }
    }
    while (!cempty())
        prefix[k++] = cpop();

    prefix[k] = '\0';
    reverseStr(prefix);
}

/* ---------- Postfix evaluation ---------- */
/* returns 1 on success, 0 on error; result stored in *res */
int evaluatePostfix(char postfix[], int *res) {
    int i;
    itop = -1;

    for (i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];

        if (isspace(c)) continue;

        if (isdigit(c)) {
            ipush(c - '0');
        } else {
            if (itop < 1) return 0;       /* not enough operands */
            int b = ipop();
            int a = ipop();
            switch (c) {
                case '+': ipush(a + b); break;
                case '-': ipush(a - b); break;
                case '*': ipush(a * b); break;
                case '/':
                    if (b == 0) {
                        printf("Error: division by zero\n");
                        return 0;
                    }
                    ipush(a / b);
                    break;
                case '^': ipush((int)pow(a, b)); break;
                default:
                    printf("Error: invalid operator '%c'\n", c);
                    return 0;
            }
        }
    }
    if (itop != 0) return 0;
    *res = ipop();
    return 1;
}

/* ---------- Helper: read a line ---------- */
void readLine(char *buf, int size) {
    fgets(buf, size, stdin);
    buf[strcspn(buf, "\n")] = '\0';
}

/* ---------- Main menu ---------- */
int main() {
    char input[MAX], postfix[MAX];
    int choice, result;

    do {
        printf("\n=== Expression Evaluation & Conversion System ===\n");
        printf("1. Infix to Postfix\n");
        printf("2. Evaluate Postfix\n");
        printf("3. Evaluate Infix\n");
        printf("4. Infix to Prefix\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); /* consume newline */

        switch (choice) {
            case 1:
                printf("Enter infix expression (e.g. (2+3)*4): ");
                readLine(input, MAX);
                infixToPostfix(input, postfix);
                printf("Postfix: %s\n", postfix);
                break;

            case 2:
                printf("Enter postfix expression (e.g. 23+4*): ");
                readLine(input, MAX);
                if (evaluatePostfix(input, &result))
                    printf("Result: %d\n", result);
                else
                    printf("Invalid expression!\n");
                break;

            case 3:
                printf("Enter infix expression (e.g. 2+3*4): ");
                readLine(input, MAX);
                infixToPostfix(input, postfix);
                printf("Postfix: %s\n", postfix);
                if (evaluatePostfix(postfix, &result))
                    printf("Result: %d\n", result);
                else
                    printf("Invalid expression!\n");
                break;

            case 4:
                printf("Enter infix expression (e.g. (2+3)*4): ");
                readLine(input, MAX);
                infixToPrefix(input, postfix);
                printf("Prefix: %s\n", postfix);
                break;

            case 5:
                printf("Goodbye!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 5);

    return 0;
}