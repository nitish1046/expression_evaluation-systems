# Expression Evaluation & Conversion System

## 📌 Project Description

The **Expression Evaluation & Conversion System** is a menu-driven project developed using the C programming language.

This project uses the **Stack Data Structure** to convert mathematical expressions from Infix to Postfix and Prefix notation and evaluate mathematical expressions.

It provides a simple interface where users can select different operations.

## 🚀 Features

- Infix to Postfix Conversion
- Postfix Expression Evaluation
- Infix Expression Evaluation
- Infix to Prefix Conversion
- Operator Precedence Handling
- Bracket Handling
- Division by Zero Error Handling
- Menu-Driven Interface

## 🛠️ Technologies Used

- Programming Language: C
- Data Structure: Stack
- Compiler: GCC

## 📚 Header Files Used

| Header File | Purpose |
|---|---|
| `stdio.h` | Input and Output |
| `ctype.h` | Character Checking |
| `string.h` | String Operations |
| `math.h` | Power Calculation |

## 🧠 Data Structures Used

This project uses two stacks:

**1. Character Stack**
- Used for Infix to Postfix conversion.
- Used for Infix to Prefix conversion.

**2. Integer Stack**
- Used for Postfix expression evaluation.
- Stores integer operands and calculation results.

## 📋 Project Menu

```text
=== Expression Evaluation & Conversion System ===

1. Infix to Postfix
2. Evaluate Postfix
3. Evaluate Infix
4. Infix to Prefix
5. Exit

Enter choice:
```

## 💻 Sample Outputs

### 1. Infix to Postfix

Input:
```text
A+B*C
```

Output:
```text
ABC*+
```

### 2. Evaluate Postfix

Input:
```text
23+4*
```

Output:
```text
Result: 20
```

### 3. Evaluate Infix

Input:
```text
2+3*4
```

Output:
```text
Postfix: 234*+
Result: 14
```

### 4. Infix to Prefix

Input:
```text
A+B*C
```

Output:
```text
Prefix: +A*BC
```

## ⚙️ How to Run the Project

**Step 1:** Clone the repository.

```bash
git clone YOUR
