# AVL Tree Insertion: Insert 44

## Assignment

Generate an AVL tree using:

`40, 30, 50, 20, 60, 35, 45, 46, 41, 70`

Then insert the new element `44` and write a program that performs the insertion while checking and correcting any imbalance.

## How the program works

1. Inserts the original values using Binary Search Tree (BST) rules.
2. Updates the height of each affected node.
3. Calculates the balance factor: `height(left) - height(right)`.
4. Checks for LL, RR, LR, or RL imbalance.
5. Performs the required rotation.
6. Inserts `44` and displays the resulting AVL tree.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Create an empty AVL tree]
    B --> C[Insert the given elements using BST rules]
    C --> D[Update node height]
    D --> E[Calculate balance factor]
    E --> F{Is node unbalanced?}
    F -- Yes --> G[Identify LL, RR, LR or RL case]
    G --> H[Perform required rotation]
    F -- No --> I[Continue insertion]
    H --> I
    I --> J{More original elements?}
    J -- Yes --> C
    J -- No --> K[Insert new element 44]
    K --> L[Update heights and check balance]
    L --> M{Is node unbalanced?}
    M -- Yes --> N[Perform required rotation]
    M -- No --> O[Display final AVL tree]
    N --> O
    O --> P([End])
```

## Final tree after inserting 44

The exact parent-child structure is:

```text
             45
           /    \
         40      50
        /  \    /  \
      30   41  46   60
     / \     \         \
    20 35    44         70
```

## Expected inorder traversal

```text
20 30 35 40 41 44 45 46 50 60 70
```

## Rotation required when inserting 44

The insertion of `44` makes the original root node `40` right-heavy (balance factor = -2). Its right child `50` is left-heavy (balance factor = +1).

This is a **Right-Left (RL) case**:

1. Perform a right rotation on node `50`.
2. Perform a left rotation on node `40`.

The new root becomes `45`, restoring AVL balance.

## Compile and run

### Windows (MinGW)

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o avl_tree.exe
avl_tree.exe
```

### Linux / macOS

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o avl_tree
./avl_tree
```

## Time complexity

| Operation | Complexity |
|---|---|
| AVL insertion | O(log n) |
| Balance factor calculation | O(1) |
| Single rotation | O(1) |

## Project files

- `main.cpp` — complete C++ implementation.
- `README.md` — assignment description, flowchart, explanation and instructions.
- `.gitignore` — ignores compiled output files.
