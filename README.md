# AVL Tree Insertion (C++)

Inserts keys into an AVL tree, checks the balance factor after each insertion, and fixes any imbalance with rotations.

## Files
- `main.cpp`: the AVL tree code
- Flow diagram: uploaded as a screenshot in this repo

## How it works
1. Insert the key like a normal BST
2. Update node heights
3. Compute balance = height(left) - height(right)
4. If the balance is above 1 or below -1, apply the matching case: Left-Left, Right-Right, Left-Right or Right-Left

## Example
Insert 40, 30, 50, 20, 60, 35, 45, 46, 41, 70, then 44.

Inserting 44 unbalances node 40 (Right-Left case). The fix is a right rotation at 50, then a left rotation at 40. The new root is 45.

Preorder output: `45 40 30 20 35 41 44 50 46 60 70`
