<div align="center">

# 📚 CSCI2100 Quiz 2 Summary Notes

**Data Structures**  
*Department of Computer Science and Engineering*  
*The Chinese University of Hong Kong*  

**Academic Year**: 2024/2025 Winter Term  
**Purpose**: Quiz 2 Preparation

</div>

## **🎯 Table of Contents**
- [List](#-list)
- [Selection Sort](#️-selection-sort)
- [Big Oh Notation](#-big-oh-notation)
- [Merge Sort Algorithm](#️-merge-sort)
- [Arrays and Pointers in C](#-arrays-and-pointers-in-c)
- [Quicksort Algorithm](#️️-quicksort-algorithm)
- [Trees](#-trees)
- [Binary Search Tree](#-binary-search-tree)
- [AVL Binary Search Tree](#️-avl-binary-search-tree)
- [Reminders](#️-reminders)

## **📃 List**

### **🫥 Introduction**
```h
/**
 * File: list.h
 */

typedef struct listCDT *listADT;
typedef int listElementT;

listADT EmptyList(void);
listADT Cons(listElementT, listADT);
listElementT Head(listADT);
listADT Tail(listADT);
int ListIsEmpty(listADT);
```

```c
/**
 * File: list.c
 */

#include <stdlib.h>
#include "list.h"

struct listCDT {
  listElementT head;
  listADT tail;
};
```

### **🪹 Operations: Empty List**
```c
/**
 * File: list.c
 */

/* ... */

listADT EmptyList(void) {
  return NULL;
}
```

### **🏗️ Operations: Construction**
```c
/**
 * File: list.c
 */

/* ... */

listADT Cons(listElementT h, listADT t) {
  listADT list = (listADT) malloc(sizeof(*list));
  list->head = h;
  list->tail = t;
  return list;
}
```

### **🤯 Operations: Head**
```c
/**
 * File: list.c
 */

/* ... */

listElementT Head(listADT list) {
  if (ListIsEmpty(list)) exit(EXIT_FAILURE);
  return list->head;
}
```

### **🪡 Operations: Tail**
```c
/**
 * File: list.c
 */

/* ... */

listADT Tail(listADT list) {
  if (ListIsEmpty(list)) exit(EXIT_FAILURE);
  return list->tail;
}
```

### **✅ Operations: List Is Empty**
```c
/**
 * File: list.c
 */

/* ... */

int ListIsEmpty(listADT list) { 
  return list == NULL;
}
```

### **➕ Additional Operations**

#### **1. Append**
```c
/**
 * File: main.c
 */

#include "list.h"

listADT Append(listElementT element, listADT list) {
  if (ListIsEmpty(list)) {
    return Cons(element, EmptyList());
  }
  return Cons(Head(list), Append(element, Tail(list)));
}
```

#### **2. Remove Element**

```c
/**
 * File: main.c
 */

#include "list.h"

// Remove first index that has the same value as element
listADT RemoveE(listElementT element, listADT list) {
  if (ListIsEmpty(list)) return list;
  if (Head(list) == element) return Tail(list); // Cons(Head(Tail(list)), Tail(Tail(list)))
  return Cons(Head(list), RemoveE(element, Tail(list)));
}
```

#### **3. Count Element Occurrence**
```c
/**
 * File: main.c
 */

#include "list.h"

// Count occurrence of the element
int count(listElementT element, listADT list) {
  if (ListIsEmpty(list)) return 0;

  return (Head(list) == element) ? 1 + count(element, Tail(list)) : count(element, Tail(list));
}
```

#### **4. Count Length of List**
```c
/**
 * File: main.c
 */

#include "list.h"

// Count Length of the List
int length(listADT list) {
  if (ListIsEmpty(list)) return 0;
  return 1 + length(Tail(list));
}
```

#### **5. Position of an Element in the List**
```c
/**
 * File: main.c
 */

#include "list.h"

// Find the index of the element in the list
int index(listElementT element, listADT list) {
  // Base case
  if (ListIsEmpty(list)) return -1;

  // Check case
  if (Head(list) == element) return 1;

  int position = index(element, Tail(list));
  return (position == -1) ? -1 : 1 + position;
}
```


## **▶️ Selection Sort**

```c
void SelectionSort(int array[], int length) {
  for (int i = 0; i < length; i++) {
    int smallest;
    smallest = i;
    for (int j = i + 1; j < length; j++) {
      if (array[j] < array[smallest]) smallest = j;
    }
    {
      int tmp = array[i];
      array[i] = array[smallest];
      array[smallest] = tmp;
    }
  }
}
```

**Time Complexity:** $O(n^2)$, because it iterates $n(n+1)/2$ times.  
$n + n-1 + n-2 + ... + 3 + 2 + 1$  

That is to say, if it takes **10** seconds to sort an array of **n** integers, then it takes roughly **40** seconds to sort an array of **2n** integers.

So, selection sort is actually a **slow** sorting algorithm.

**Example: Sort [7, 1, 1, 8, 6, 5, 6, 9]**  
![Selection Sort Diagram Example](./Assets/SelectionSortDiagram.png "Selection Sort Diagram")


## **😃 Big Oh Notation**
The **big-O notation** gives a *qualitative* insight as to how changes in problem size affect the performance of an algorithm when the problem size is large.  

$O(n^2)$ is read as **big-oh of *N* squared**  

```c
int NumberOfZeroes(double A[], int n) {
  int total = 0;
  for (int i = 0; i < n; i++) if (A[i] == 0.0) total++;
  return total;
}
```
The complexity of **`NumberOfZeroes`** is $O(n)$.  
When a function has complexity $N+1$, it is said to have the complexity $O(n)$, because when N is large, the term 1 ceases to be of huge significance.

⚠️ **Like the complexity $n^2/2 + n/2$ is said to have the complexity $O(n^2)$, because n/2 is insignificant when n is large and the coefficient of $n^2$ which is $1/2$ does not affect the growth pattern.**

### **Rules in Big-Oh Complexity**
1. Remove all constant factors
2. Remove all coefficients
3. Constant complexity is always denoted as $O(1)$

<div align="center">

## **✌️ Merge Sort**

We first consider the merger of two sorted arrays into one sorted arrays.  
```mermaid
graph LR
  B["[4,5,8,9]"] --> A["[1,2,4,5,6,8,8,9]"]
  C["[1,2,6,8]"] --> A
```

</div>

### **⚠️ Remember: MergeSort is a type void function and the parameters are as follows**
```c
void Merge(int mergedArray[], int a1[], int n1, int a2[], int n2) {
  int p1 = 0, p2 =  0, index = 0;

  while (p1 < n1 && p2 < n2) {
    if (a1[p1] < a2[p2]) mergedArray[index++] = a1[p1++];
    else mergedArray[index++] = a2[p2++]; 
  }

  while (p1 < n1) mergedArray[index++] = a1[p1++];

  while (p2 < n2) mergedArray[index++] = a2[p2++];
}
```

### **🪡 The Merge Sort Algorithm**
In general, if **a1** and **a2** are already sorted, then the merged result will be sorted naturally.  

This is the basic idea of the **merge sort** algorithm:  
1. First, if the array is empty, then it is already sorted.
2. Otherwise, if the array has only 1 element, then it is already sorted.
3. Otherwise, divide the array to be sorted into two new subarrays.

```c
void MergeSort(int array[], int n) {
  int n1, n2, *a1, *a2;
  if (n <= 1) return;
  n1 = n/2; n2 = n - n1;
  a1 = (int*) malloc(n1 * sizeof(int));
  for (int i = 0; i < n1; i++) a1[i] = array[i];
  a2 = (int*) malloc(n2 * sizeof(int));
  for (int i = 0; i < n2; i++) a2[i] = array[i + n1];
  
  // THE MAGIC PART
  MergeSort(a1, n1); MergeSort(a2, n2);
  Merge(array, a1, n1, a2, n2);
}
```

### 🧬 **Complexity of Merge Sort**

Merge Sort follows a divide-and-conquer strategy that recursively splits and merges arrays. Here's how its complexity unfolds:

#### 🔁 Recursive Breakdown
- Start with an array of size **N**
- Split into:
  - 2 arrays of size **N/2**
  - 4 arrays of size **N/4**
  - 8 arrays of size **N/8**
  - ...
- This continues until each subarray has size **1**

#### 🧠 Depth of Recursion
The number of levels in this recursive tree is **k**, where:  
$2^k = N \quad \Rightarrow \quad k = \log_2(N)$

#### ⚙️ Work Per Level
At each level, we perform **N operations** to merge subarrays.

#### 📈 Final Complexity
Total work across all levels: $O(nlog(n))$


## **👉 Arrays and Pointers in C**
```c
void printArray(int A[], int n) {
  for (int i = 0; i < n; i++) printf("%d ", A[i]);
  printf("\n");
}

void main() {
  int A[10] = {1, 3, 5, 7, 11, 13, 17, 23, 29, 31};
  printArray(A + 3, 4); // Output: 7 11 13 17
  int *p = A;
  printArray(p + 3, 4); // Output: 7 11 13 17
}
```

## **🏃‍♂️‍➡️ Quicksort Algorithm**

#### Basic idea of the **quicksort** algorithm:
- First, if the array is empty, or has only 1 element, then it is already sorted. **⚠️ Same for all sorting algorithm**
- Otherwise, choose a **pivot** and rearrange the elements in the array so that large elements are moved toward the end and small elements towards the beginning.
- Finally sort the two subarrays.

We usually simply take the **first element** of the array as the pivot.

To arrange the array, we use the following method:
<img src="./Assets/Quicksort Algorithm.jpg" />

#### **🪓 Partition Implementation**

```c
static int Partition(int array[], int n) {
  int p, q, pivot;
  pivot = array[0], p = 1, q = n-1;
  while (1) {
    while (p < q && array[q] >= pivot) q--;
    while (p < q && array[p] < pivot) p++;
    if (p == q) break;
    {
      int tmp;
      tmp = array[p];
      array[p] = array[q];
      array[q] = tmp;
    }
  }
  if (array[p] >= pivot) return 0;
  array[0] = array[p]; array[p] = pivot;
  return p;
}

// ⚠️ Requires FURTHER ATTENTION

void QuickSort(int array[], int n) {
  int pivotPosition;
  if (n <= 1) return;
  pivotPosition = Partition(array, n);

  QuickSort(array, pivotPosition);
  QuickSort(array+pivotPosition+1, n-pivotPosition-1);
}
```

#### **🧬 Complexity of Quicksort**
- Worst-case complexity of Quicksort is $O(n^2)$, which happens when the array is already sorted.
- Average-case complexity of Quicksort is $O(N.log(N))$

> On average, Quicksort is the **fastest** sorting algorithm in practice


## **🌲 Trees**

### **❓ Terminologies**

<img src="./Assets/Tree Terminology 1.jpg" height="300"/>
<img src="./Assets/Tree Terminology 2.jpg" height="300"/>
<img src="./Assets/Tree Terminology 3.jpg" height="300"/>
<img src="./Assets/Tree Terminology 4.jpg" height="300"/>

- Node in the tree has 0, 1, or 2 children.
- Every node except the root is said to be either a <u>left child</u> or a <u>right child</u> of its parent.


## **🔎 Binary Search Tree**

### Conditions of Binary Search Tree
- Key values are unique
- At every node, the key value must be greater than all the keys in the left sub-tress, and less than all the keys in the right sub-trees.

We define two ADT's: `TreeNodeADT` and `BinaryTreeADT`

### **Operations**

```h
/**
 * File: BinaryTree.h
 */

#include <stdlib.h> // ⚠️ FOR NULL

typedef struct BinaryTreeCDT *BinaryTreeADT; // ⚠️ Don't Forget the CDT and ADT
typedef struct TreeNodeCDT *TreeNodeADT;

#define SpecialErrNode (TreeNodeADT) NULL; // ⚠️ Cast the NULL from pointer type to TreeNodeADT

BinaryTreeADT NonEmptyBinaryTree(TreeNodeADT, BinaryTreeADT, BinaryTreeADT); // Root, Left ST, Right ST
BinaryTreeADT EmptyBinaryTree(void);
BinaryTreeADT LeftSubtree(BinaryTreeADT);
BinaryTreeADT RightSubtree(BinaryTreeADT);
int TreeIsEmpty(BinaryTreeADT);
TreeNodeADT Root(BinaryTreeADT);
char *GetNodeKey(TreeNodeADT);
```

### **Finding a Node in a Binary Search Tree**
```c
#include <string.h>

TreeNodeADT FindNode(BinaryTreeADT t, char *key) {
  TreeNodeADT R, char *k, int sign;
  if (TreeIsEmpty(t)) return (SpecialErrNode); // It is normal to not find the node in a BST, so we can't do exit_failure, just return NULL
  // ⚠️ Remember C is very type essential, so you need to return a value of the same type as the function declaration type

  R = Root(t), k = GetNodeKey(R);
  sign = strcmp(k, key); // ⚠️ just do this here, so you don't need to repeat the loop everytime
  if (sign == 0) return R;
  if (sign > 0) return FindNode(LeftSubTree(t), key);
  return FindNode(RightSubTree(t), key); 
}
```

### **Insert a Node**
```c
#include <string.h>

BinaryTreeADT InsertNode(BinaryTreeADT t, TreeNodeADT n) {
  TreeNodeADT root = Root(t);
  if (TreeIsEmpty(t)) return NonEmptyBinaryTree(n, EmptyBinaryTree(), EmptyBinaryTree());
  int sign = strcmp(GetNodeKey(root), n);
  if (sign == 0) return NonEmptyBinaryTree(n, LeftSubtree(t), RightSubtree(t));
  if (sign > 0) return NonEmptyBinaryTree(root, LeftSubtree(t), InsertNode(RightSubtree(t), n));
  NonEmptyBinaryTree(root, InsertNode(LeftSubtree(t), n), RightSubtree(t));  
}
```
### **FindMinNode**
```c
TreeNodeADT FindMinNode(BinaryTreeADT t) {
  if (TreeIsEmpty(t)) return SpecialErrNode;
  if (TreeIsEmpty(LeftSubtree(t))) return Root(t);
  return FindMinNode(LeftSubtree(t));
}
```

### **⚠️⚠️ DeleteNode**

#### Case 1: If the node to be deleted is not the root, then it is easy
1. Delete the node from the left/right subtree
2. Replace the subtree

#### Case 2a: If the node to be deleted is the root, and the root has no child, then it is easy
1. Return an empty binary tree

#### Case 2b: If the node to be deleted is the root, and the root has one child, then it is easy
1. Return the left/right subtree

#### Case 2c: If the node to be deleted is the root, and the root has two children, then it is easy
1. Find the node with the smallest key in the right subtree
2. Delete it from the right subtree
3. Use it as the root

```c
#include <stdlib.h>
#include <string.h>

BinaryTreeADT DeleteNode(BinaryTreeADT t, char* k) {
  if (TreeIsEmpty(t)) exit(EXIT_FAILURE);
  int sign = strcmp(k, GetNodeKey(Root(t));

  // Case 1
  if (sign < 0) return NonEmptyBinaryTree(Root(t), DeleteNode(LeftSubtree(t), k), RightSubtree(t));
  if (sign > 0) return NonEmptyBinaryTree(Root(t), LeftSubtree(t), DeleteNode(RightSubtree(t), k));

  // Case 2c
  if (!TreeIsEmpty(LeftSubtree(t)) && !TreeIsEmpty(RightSubtree(t))) {
    TreeNodeADT new_root = FindMinNode(RightSubtree(t));
    return NonEmptyBinaryTree(new_root, LeftSubtree(t), DeleteNode(RightSubtree(t), GetNodeKey(new_root))); 
  }

  // Case 2a and 2b
  return (TreeIsEmpty(RightSubtree(t))) ? LeftSubtree(t) : RightSubtree(t);
}
```

```md
# Case 0: If the tree is empty, then this is an error
```

### **Implementation of the Header File**
```h
/**
 * File: BinaryTree.h
 */

#include <stdlib.h>
#include <stdbool.h> // for bool

typedef struct BinaryTreeCDT *BinaryTreeADT;
typedef struct TreeNodeCDT *TreeNodeADT;

#define SpecialErrNode (TreeNodeADT) NULL

BinaryTreeADT NonEmptyBinaryTree(TreeNodeADT, BinaryTreeADT, BinaryTreeADT);
BinaryTreeADT EmptyBinaryTree(void);
BinaryTreeADT LeftSubtree(BinaryTreeADT);
BinaryTreeADT RightSubtree(BinaryTreeADT);
bool TreeIsEmpty(BinaryTreeADT);
TreeNodeADT Root(BinaryTreeADT);
char *GetNodeKey(TreeNodeADT);

// Add these:
TreeNodeADT NewTreeNode(char*, int);
int GetNodeData(TreeNodeADT);

```

```c
/**
 * File: BinaryTree.c
 */

#include "BinaryTree.h" // ⚠️ Remember This!
#include <string.h>

struct TreeNodeCDT {
  char *key;
  int nodeData;
}; // ⚠️ Don't forget the semicolon

struct BinaryTreeCDT {
  TreeNodeADT rt; // ⚠️ Do not forget this
  BinaryTreeADT lst;
  BinaryTreeADT rst;
}; // ⚠️ Don't forget the semicolon

BinaryTreeADT NonEmptyBinaryTree(TreeNodeADT root, BinaryTreeADT left, BinaryTreeADT right) {
  BinaryTreeADT nTree = (BinaryTreeADT) malloc(sizeof(*nTree));
  nTree->rt = root;
  nTree->lst = left;
  nTree->rst = right;
  return nTree;
} 

BinaryTreeADT EmptyBinaryTree(void) {
  return (BinaryTreeADT) NULL;
}

BinaryTreeADT LeftSubtree(BinaryTreeADT t) {
  if (TreeIsEmpty(t)) exit(EXIT_FAILURE);
  return t->lst;
}

BinaryTreeADT RightSubtree(BinaryTreeADT t) {
  if (TreeIsEmpty(t)) exit(EXIT_FAILURE);
  return t->rst;
}

bool TreeIsEmpty(BinaryTreeADT t) {
  return t == (BinaryTreeADT) NULL;
}

TreeNodeADT Root(BinaryTreeADT t) {
  if (TreeIsEmpty(t)) exit(EXIT_FAILURE); // ⚠️ Don't forget this
  return t->rt;
}

// ⚠️ Don't do this, because if you return this, you'll be able to change the key, which you don't want to allow
// char* GetNodeKey(TreeNodeADT node) {
//   if (node == SpecialErrNode) exit(EXIT_FAILURE);
//   return node->key;
// }

char *GetNodeKey(TreeNodeADT N) {
  char *k;
  if (N == SpecialErrNode) exit(EXIT_FAILURE);
  k = malloc(sizeof(char)*(strlen(N->key) + 1));
  strcpy(k, N->key);
  return k;
}

TreeNodeADT NewTreeNode(char* k, int v) {
  TreeNodeADT nNode = (TreeNodeADT) malloc(sizeof(*nNode));
  nNode->key = (char*) malloc(sizeof(char)*(strlen(k) + 1)); // ⚠️ Don't forget this for string declaration
  // nNode->key = k; ⚠️ Using this is dangerous, because if k is changed, then the nNode->key will be changed too
  strcpy(nNode->key, k);
  nNode->nodeData = v;
  return nNode;
}

int GetNodeData(TreeNodeADT node) {
  return node->nodeData;
}
```

## **⚖️ AVL Binary Search Tree**
Trees created by consecutive **`InsertNode`** calls are in general unbalanced.

### **What is a Balanced Binary Search Tree?**
A tree is balanced if, at each node, the heights of the left and right subtrees differ by at most one.

### **What is an AVL Tree?**

An **AVL** (Adelson-Velskii and Landis) tree is a binary search tree with balanced condition.  

An AVL tree is identical to a binary search tree, except that for every node in the tree, the height of the left and right subtrees can differ by at most 1.

How does AVL Tree solve the unbalanced problem? **Rotation**

### **Single Rotation**
First, we consider when a new node is inserted into the left subtree of the left child.

<div style="display:flex">

<img src="./Assets/Unbalanced Tree Left-Left 1.jpg" height="300" />
<div>

Node $N_2$ violates the AVL balance property after a new node is inserted into the tree.  
The tree is rebalanced by a **single right** rotation.

<img src="./Assets/AVL Tree Single Right Rotation.jpg" height="250" />
</div>
</div>

#### Another Single Right Rotation Example
<img src="./Assets/AVL Tree Single Right Rotation Example 1.jpg"/>  

<br />

Second, we consider when a new node is inserted into the **right subtree of the right child.**  

<div style="display:flex">

<img src="./Assets/Unbalanced Tree Right-Right 1.jpg" height="300" />
<div>

Node $N_1$ violates the AVL balance property after a new node is inserted into the tree.  
The tree is rebalanced by a **single left** rotation.

<img src="./Assets/AVL Tree Single Left Rotation.jpg" height="250" />
</div>
</div>

### **📋 Single Rotation: Case Example**
**Insert: [3, 2, 1, 4, 5, 6]**  
<img src="./Assets/AVL Tree - Single Rotation Case Example.jpg" />

#### We have so far considered two cases:
1. Case 1: A new node is inserted into the left subtree of the left child.
2. Case 2: A new node is inserted into the right subtree of the right child.
  
Now we consider when an new node is inserted into the right subtree of the left child. For this case and the opposite, we can do **Double Rotation**.

### **2️⃣ Double Rotation**
We consider again when a new node is inserted into the right subtree of the left child.  
<img src="./Assets/AVL Tree Left-Right Double Rotation.jpg" />

The case for Right-Left Double Rotation is similar.

#### Now, we have two more cases that we have considered:
3. Left-Right Double Rotation: A new node is inserted into the right subtree of the left child.
4. Right-Left Double Rotation: A new node is inserted into the left subtree of the right child.

### **❓ How to implement this AVL Tree?**
```h
/**
 * File: AVLTreeADT.h
 */

#include <stdio.h>

typedef struct AVLTreeCDT *AVLTreeADT;
typedef struct TreeNodeCDT *TreeNodeADT;

AVLTreeADT NonEmptyAVLTree(TreeNodeADT, AVLTreeADT, AVLTreeADT);
AVLTreeADT EmptyAVLTree(void);
AVLTreeADT LeftAVLSubtree(AVLTreeADT);
AVLTreeADT RightAVLSubtree(AVLTreeADT);
int AVLTreeIsEmpty(AVLTreeADT); 
int AVLTreeHeight(AVLTreeADT); // NEW
TreeNodeADT AVLRoot(AVLTreeADT);
/* ---------- */
TreeNodeADT NewTreeNode(char*, int);
char* GetNodeKey(TreeNodeADT);
int GetNodeData(TreeNodeADT);
```

#### Now, let's write the function for single rotation
```c
AVLTreeADT LeftRotate(AVLTreeADT t) {
  AVLTreeADT RSubTree;
  AVLTreeADT NewLSubtree;

  RSubtree = RightAVLSubtree(t); // ⚠️ Not RightSubtree(t)
  NewLSubtree = NonEmptyAVLTree(AVLRoot(t), LeftAVLSubtree(t), LeftAVLSubtree(RSubtree)); // ⚠️ AVLRoot(t) not Root(t)
  return NonEmptyAVLTree(AVLRoot(RSubtree), NewLSubtree, RightAVLSubtree(RSubtree));
}

AVLTreeADT RightRotate(AVLTreeADT t) {
  AVLTreeADT LSubTree;
  AVLTreeADT NewRSubtree;

  LSubTree = LeftAVLSubtree(t);
  NewRSubtree = NonEmptyAVLTree(AVLRoot(t), RightAVLSubtree(LSubTree), RightAVLSubtree(t));
  return NonEmptyAVLTree(AVLRoot(LSubtree), LeftAVLTree(LSubtree), NewRSubtree);
}
```

#### Now, let's write the function for double rotation
```c
AVLTreeADT RightLeftRotate(AVLTreeADT t) {
  AVLTreeADT t1;
  t1 = NonEmptyAVLTree(AVLRoot(t), LeftAVLSubtree(t), RightRotate(RightAVLSubtree(t)));
  return LeftRotate(t1);
}

AVLTreeADT LeftRightRotate(AVLTreeADT t) {
  AVLTreeADT t1;
  t1 = NonEmptyAVLTree(AVLRoot(t), LeftRotate(LeftAVLSubtree(t)), RightAVLSubtree(t));
  return RightRotate(t1);
}
```

#### Now, we are ready to make the AVLInsertNode function
```c
AVLTreeADT AVLInsertNode(TreeNodeADT X, AVLTreeADT T) {
  // Base Case: empty tree
  if (AVLTreeIsEmpty(T)) return NonEmptyAVLTree(X, EmptyAVLTree(), EmptyAVLTree());
  int sign = strcmp(GetNodeKey(X), GetNodeKey(AVLRoot(T)));

  if (sign == 0) return NonEmptyAVLTree(X, LeftAVLSubtree(T), RightAVLSubtree(T));

  if (sign < 0) {
    AVLTreeADT NewTree = NonEmptyAVLTree(AVLRoot(T), AVLInsertNode(X, LeftAVLSubtree(T)), RightAVLSubtree(T));
    if (AVLTreeHeight(LeftAVLSubtree(NewTree)) - AVLTreeHeight(RightAVLSubtree(NewTree)) == 2)
      return (strcmp(GetNodeKey(X), GetNodeKey(AVLRoot(LeftAVLSubtree(NewTree)))) < 0) ? RightRotate(NewTree) : LeftRightRotate(NewTree);
    return NewTree; 
  }

  if (sign > 0) {
    AVLTreeADT NewTree = NonEmptyAVLTree(AVLRoot(T), LeftAVLSubtree(T), AVLInsertNode(X, RightAVLSubtree(T)));
    if (AVLTreeHeight(RightAVLSubtree(NewTree)) - AVLTreeHeight(LeftAVLSubtree(NewTree)) == 2)
      return (strcmp(GetNodeKey(X), GetNodeKey(AVLRoot(RightAVLSubtree(NewTree)))) > 0) ?
      LeftRotate(NewTree) : RightLeftRotate(NewTree);
    return NewTree;
  }
}
```

#### Not forgetting, we also need to make the AVLTreeHeight function
```c
int AVLTreeHeight(AVLTreeADT t) {
  if (AVLTreeIsEmpty(t)) return 0;

  int height_right = AVLTreeHeight(RightAVLSubtree(t));
  int height_left = AVLTreeHeight(LeftAVLSubtree(t));

  return 1 + (height_right > height_left ? height_right : height_left);
}
```

## **⚠️ Reminders**
- Learn how to make the implementation functions without recursion
- Revise DeleteNode function
- `strcpy(<destination>, <source>);`
- Need to relearn **`merge sort algorithm`**
