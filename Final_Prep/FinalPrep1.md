# 📚 CSCI2100 Final Exam Summary Notes

**Data Structures**  
*Department of Computer Science and Engineering*  
*The Chinese University of Hong Kong*  

**Academic Year**: 2024/2025 Winter Term  
**Purpose**: Final Exam Preparation

---

## **🎯 Table of Contents**
- [Pointers in C](#-pointers-in-c)
- [Structures in C](#-structures-in-c)
- [Stack](#-stack)
- [Queue](#-queue)
- [Symbol Table](#-symbol-tables)
- [Function Pointers](#function-pointers)
- [Recommended Exercise: Counting Words](#-recommended-exercise-counting-words)
- [Recommended Exercise: Command Dispatch Tables](#-recommended-exercise-command-dispatch-tables)
- [List](#-list)
- [Selection Sort](#️-selection-sort)
- [Big Oh Notation](#-big-oh-notation)
- [Merge Sort Algorithm](#️-merge-sort)
- [Arrays and Pointers in C](#-arrays-and-pointers-in-c)
- [Quicksort Algorithm](#️️-quicksort-algorithm)
- [Trees](#-trees)
- [Binary Search Tree](#-binary-search-tree)
- [AVL Binary Search Tree](#️-avl-binary-search-tree)
- [Midterm Reminders](#️-reminders)

---


## � **Pointers in C**

### 📜 **Variable Declaration**
```c
int i;      // Integer variable
int *pi;    // Integer pointer variable
```

**Visual Representation:**
```mermaid
graph LR
    A["int i<br/>(Integer Variable)"] 
    B["int *pi<br/>(Pointer to Integer)"]
```

### 🤯 **Memory Allocation and Assignment**

#### Step 1: Initialize Variables
```c
i = 4;                              // Assign value to integer
pi = (int*) malloc(sizeof(int));    // Allocate memory for pointer
```

**Memory State:**
```mermaid
graph LR
    A["i = 4"] 
    B["pi"] --> C["[uninitialized]<br/>allocated memory"]
    
```

#### Step 2: Assign Value Through Pointer
```c
*pi = 7;    // Dereference pointer and assign value
```

**Final Memory State:**
```mermaid
graph LR
    A["i = 4"] 
    B["pi"] --> C["7<br/>initialized memory"]
```

### 👍 **Memory Management Best Practices**

> **⚠️ Important Note on Memory Allocation**
> 
> **Recommended Approach:**
> ```c
> pi = (int*) malloc(sizeof(int));    // ✅ Type-safe allocation
> pi = (int*) malloc(sizeof(*pi));    // ✅ Even better - automatic sizing
> ```
> 
> **Avoid:**
> ```c
> pi = (int*) malloc(sizeof(8));      // ❌ Confusing
> pi = (int*) malloc(8);              // ❌ Hard-coded size - not portable
> ```
> 
> **Rationale:** Hard-coding memory sizes (like `8`) makes code non-portable and error-prone. Always use `sizeof()` to ensure correct memory allocation regardless of platform architecture.

### **Key Concepts Summary**

| Concept | Description | Example |
|---------|-------------|---------|
| **Variable Declaration** | Creating storage for data | `int i;` |
| **Pointer Declaration** | Creating a variable to store memory addresses | `int *pi;` |
| **Memory Allocation** | Reserving memory space dynamically | `malloc(sizeof(int))` |
| **Dereferencing** | Accessing value at pointer's address | `*pi = 7;` |

### ✅ **Recommended Exercise**
```c
int i;
int *pi;
i = 4;

pi = &i; // pi points to i
*pi = 7; // i = 7
printf("%d\n", i); // 7
```

### ⌨️ **Use of `typedef`**
```c
int i;
int *pi;
```
We can give a name `newT` to the type of `pi`.  
```c
int i;

typedef int *newT;
newT pi;
```
#### **Example:**
```c
typedef int T1;
typedef int *T2;

T1 i;
T2 pi;

i = 4;
pi = &i;
*pi = 7;
```

> In general, if a declaration: `..... x;` defines **x** to be a <u>variable</u> of type **T**, then `typedef ..... M;` defines **M** to be a <u>name</u> for type **T**.


## 🏢 **Structures in C**
```c
struct xxCDT {int n; char a;};
struct xxCDT s1; // initialize a new structure

s1.n = 4;
s1.a = 'A';
```
```mermaid
graph LR
    A[s1] --> B[n = 4]
    A --> C[a = 'A']
```

### 👉 **Pointers to Structures in C**
```c
struct xxCDT {int n; char a;};
struct xxCDT s1; // struct xxCDT is the type name
struct xxCDT *sp;

sp = (struct xxCDT*) malloc(sizeof(struct xxCDT));
(*sp).n = 8;
(*sp).a = 'c';

// OR

sp->n = 8;
sp->a = 'c';

// OR
sp = &s1;
sp->n = 8; sp->a = 'c';
```

### ⌨️ **Use of `typedef` in structures
```c
struct xxCDT {int n; char a;};
struct xxCCDT s1;
struct xxCDT *sp;
```
Can be changed to:
```c
struct xxCDT {int n; char a;};

typedef struct xxCDT NewXXType;
NewXXType s1;
NewXXType *sp;
```

Another more usual method used in this class is: (different from the above)
```c
struct xxCDT{int n; char a;};

typedef struct xxCDT *xxADT;
xxADT sp;

// after calling malloc
sp->n = ...;
sp->a = ...;
```

> ### ⚠️ **Critical Reminder**
> Never forget to call `malloc()` when initializing a pointer for a new variable.


## 🗼 **Stack**

### 🫴 **Defining a Stack ADT**
```mermaid
graph LR
    A[ADT **Implementation** File 
    **`stack.c`**] --> B[ADT **Definition** <u>Header</u> File
    **`stack.h`**]
    C[Application Program that Uses the ADT
    **`calculator.c`**] --> B
```

```h
/*
 * File: stack.h
 */

typedef struct stackCDT *stackADT;
typedef int stackElementT;

stackADT EmptyStack(void);
void Push(stackADT stack, stackElementT element);
stackElementT Pop(stackADT stack);
int StackDepth(stackADT stack);
int StackIsEmpty(stackADT stack);
```

```c
/*
 * File: stack.c
 * Version: 1.0
 */

#include <stdlib.h>
#include "stack.h"

struct stackCDT{
    stackElementT elements[100];
    int count;
}

stackADT EmptyStack(void){
    stackADT stack = (stackADT) malloc(sizeof(*stack));
    stack->count = 0;
    return stack;
}

void Push(stackADT stack, stackElementT element){
    stack->elements[(stack->count)++] = element;
}

stackElementT Pop(stackADT stack) {
    return stack->elements[--(stack->count)];
}

int StackDepth(stackADT stack){
    return stack->count;
}

int StackIsEmpty(stackADT stack){
    return stack->count == 0;
}
```

> ### ⚠️ **Critical Reminder**
> - Don't forget that the count used as an index in stack is `stack->count` not just `count`.

### 🆕 **StackADT Version 2.0 (Fix Size Limitations)**
```c
/*
 * File: stack.c
 * Version: 2.0
 */

#include <stdlib.h>
#include "stack.h"

struct stackCDT {
    stackElementT *elements;
    int count;
    int size;
}

stackADT EmptyStack(void){
    stackADT stack = (stackADT) malloc(sizeof(*stack));
    stack->count = 0;
    stack->size = 5;
    stack->elements = (stackElementT*) malloc(stack->size * sizeof(stackElementT));
    return stack;
}

void Push(stackADT stack, stackElementT element) {
    if(stack->count == stack->size) {
        stack->size += 5;
        stack->elements = (stackElementT*) realloc(stack->elements, (stack->size) * sizeof(stackElementT));
    }
    stack->elements[(stack->count)++] = element; // ⚠️ DON'T FORGET THE `stack->` in `stack->count`
}

stackElementT Pop(stackADT stack){
    // add error message 
    if (StackIsEmpty(stack)) exit(EXIT_FAILURE);

    stackElementT rvalue = stack->elements[--(stack->count)];

    if (stack->count <= stack->size - 5) {
        stack->size -= 5;
        stack->elements = (stackElementT*) realloc(stack->elements, stack->size * sizeof(stackElementT));
    }
    return rvalue;
}

int StackDepth(stackADT stack){
    return stack->count;
}

int StackIsEmpty(stackADT stack){
    return stack->count == 0;
}
```

> ### ⚠️ **`realloc()` Function Characteristic**
> When we give or allocate a pointer with more memory space, they move the entire pointer to find a new space that is adequate for the new size.


## 🚏 **Queue**

### **Operations of Queue**
1. **Enqueue**: Inserts a new element at the rear of a queue.
2. **Dequeue**: Deletes and returns the element at the front of a queue.

<img src="./Assets/Stack_vs_Queue.png" alt="Stack vs Queue"/>

### **Queue's Terminology**
<img src="./Assets/Queue_Terminology.png" alt="Queue's Terminology"/>

### **Defining a Queue ADT**
```h
/*
 * File: stack.h
 */

typedef struct queueCDT *queueADT;
typedef int queueElementT;

queueADT EmptyQueue(void);
void Enqueue(queueADT queue, queueElementT element);
queueElementT Dequeue(queueADT queue);
int queueLength(queueADT queue);
int queueIsEmpty(queueADT queue);
```

```c
/*
 * File: queue.c
 */

#include <stdlib.h>
#include "queue.h"

typedef struct cellT {
    queueElementT value;
    struct cellT *next;
} cellT;

struct queueCDT {
    cellT *front;
    cellT *rear;
};

queueADT EmptyQueue(void){
    queueADT queue = (queueADT) malloc(sizeof(*queue));
    queue->front = NULL;
    queue->rear = NULL;
    return queue;
}

void Enqueue(queueADT queue, queueElementT element){
    cellT *temp = (cellT*) malloc(sizeof(cellT));
    temp->value = element;
    temp->next = NULL;

    // On empty queue
    if(queue->front == NULL) {
        queue->front = temp;
        queue->rear = temp;
        return;
    }

    queue->rear->next = temp;
    queue->rear = temp;
}

queueElementT Dequeue(queueADT queue){
    // On empty queue
    if(queue->front == NULL) exit(EXIT_FAILURE);

    queueElementT rvalue = queue->front->value;
    queue->front = queue->front->next;
    return rvalue;
}

int QueueLength(queueADT queue) {
    cellT *cp;
    cp = queue->front;
    int length = 0;
    while(cp != NULL) {
        cp = cp->next;
        length++;
    }
    return length;
}

int QueueIsEmpty(queueADT queue) {
    return queue->front == NULL;
}

/* End of queue.c */
```

> ### ⚠️ **Critical Reminder**
> Do not forget to include the header file in the implementation file.


## 🏓 **Symbol Tables**
| **Key** | **Value** |
|:-------:|:---------:|
| **001** | CHAN TAI MAN |
| **002** | CHEUNG KA KA |
| **003** | YEUNG WING LAM |

### ❔ **What are Symbol Tables?** 
The `value` of symbol tables can in fact be composed of a number of values. The `key` can also be anything
| **Key** | **Value** |
|:-------:|:---------:|
| **x** | int, addr 2343248, 4 bytes |
| **cp** | char*, addr 32934, 4 bytes |
| **st** | struct, addr 458340, 4600 bytes |

> ### 🔧 **Operations**
> **Look up** a value in the table. (Users do not need to know how the value of a particular key is found in the table)    
> **Enter** a value with its associated key. (If an old value exits for the same key, then the old value will be *replaced* by the new value)

### 😶‍🌫️ **Designing the Header File**
Since the `value` of an entry can be anything, we shall design the symbol table to be tables of **`pointers to values`**.  
For simplicity, we assume that the keys are all strings of characters.  
> ⚠️ **Note:** In C, a pointer to something's is of type `void*`. The `void*` type is defined to be compatible with any pointer type.

```h
/*
 * File: symtab.h
 */

typedef struct symtabCDT *symtabADT;

symtabADT EmptySymbolTable(void);
void Enter(symtabADT table, char *key, void *value); // accepts value of type ANYTHING
void *Lookup(symtabADT table, char *key); // returns the value
```

> ### 🛑 **Hashing**
> The method a reducing a search key to an integer in a fixed range.  
> Symbol Tables that use a hash function are called **`Hash Tables`**.  
> But hash codes can be the same for several keys, this case is called **collision**.  
> One Solution is to <u>chain them up.</u>

### Implementation File of Symtab
```c
/*
 * File: symtab.c
 */

#include <stdlib.h>
#include <string.h>
#include "symbtab.h"

typedef struct cellT {
    char *key;
    void *value;
    struct cellT *next;
} cellT;

struct symtabCDT {
    cellT *buckets[101];
}

symtabADT EmptySymbolTable(void){
    symtabADT table = (symtabADT) malloc(sizeof(*table));

    for(int i = 0; i <= 101; i++){
        table->buckets[i] = NULL;
    }

    return table;
}

void Enter(symtabADT table, char *key, void *value){
    int hashCode; cellT *cp;
    hashCode = Hash(key, 101);
    cp = FindCell(table->buckets[hashCode], key);
    if(cp == NULL) { /* ⚠️ New Entry */
        cp = (cellT*) malloc(sizeof(*cp));
        cp->key = (char*)malloc(sizeof(char) * (strlen(key) + 1));
        strcpy(cp->key, key);
        cp->next = table->buckets[hashCode];
        table->buckets[hashCode] = cp;
    }
    cp->value = value;
}

static cellT* FindCell(cellT* cp, char* key){ // only callable from this file `symtab.c`

    while ((cp != NULL ? strcmp(cp->key, key) != 0 : 0)) {
        cp = cp->next;
    }
    return cp;

}

void *Lookup(symtabADT table, char *key){
    cellT *cp = FindCell(table->buckets[Hash(key, 101)], key);
    if (cp == NULL) return NULL;
    return cp->value;
}
```

### **Hash Function**
```c
#define Multiplier -1664117991L // long

int Hash(char *s, int nBuckets){
    int i;
    unsigned long hashCode;
    hashcode = 0;
    for(i = 0; s[i] != '\0'; i++){
        hashcode += hashcode * Multiplier + s[i];
    }
    return hashcode % nBuckets;
}
```

> **The way to choose a multiplier is beyond the scope of this course.**  
> `hashcode << 5` means `hashcode * 32`  
> <br/>
> A good hash function should be:
> 1. Be correct (produce a number within the range);
> 2. reduce the number of collisions;
> 3. achieve an even distribution of the keys; and meanwhile
> 4. be easy and quick to compute.  
> <br/>
> 
> The method we have been discussing is called **`Separate Chaining`**.  
> Load Factor $\lambda$ = ***N***<sub>entries</sub>/***N***<sub>buckets</sub>  
> 1. If there are too few buckets (load factor is large), then **collisions are more likely to happen**.
> 2. If the load factor is too small, then there are more empty buckets, which wastes a certain amount of space.
> 3. We can have $\lambda \ge 1$ in separate chaining.

### 🚪 **Open Addressing Hashing**
```c
Enter(table, "Principal", vp);
Enter(table, "Waiter", wp);
```
<img src="./Assets//Open_Addressing_Hash.png" alt="Open Addressing Hashing"/>

In an open addressing hashing scheme, all items are store **within** the table. When collisions occur, other positions in the table are *probed* until an empty bucket is found.  
> In general the load factor should be below $\lambda = 0.5$ for open addressing hashing.  
> 
> There are three common collision resolution strategies in open addressing hashing.
> 1. Linear Probing
> 2. Quadratic Probing
> 3. Double Hashing

### **Linear Probing**
<img src="./Assets/Linear_Probing.png" alt="Linear Probing Example" />

> #### **Primary Clustering in Linear Probing**
> Any key that hashes into a cluster requires several attempts to resolve the collision, and then it will add to the cluster.  
> This effect is known as **primary clustering** (the tendency of linear probing hash tables to form long, **contiguous blocks of filled slots**).

### **Quadratic Probing**
Quadratic Probing is a collision resolution method that eliminates the primary clustering problem of linear probing. The popular choice is $F(i)=i^2$.

### **Double Hashing**
We use a second hash function and use: $F(i)=i.Hash_2(key, n)$  
h<sub>0</sub> = hash(key, n)  
h<sub>1</sub> = (h<sub>0</sub> + hash<sub>2</sub>(key, n)) % ***N***<sub>buckets</sub>   
h<sub>2</sub> = (h<sub>0</sub> + 2.hash<sub>2</sub>(key, n)) % ***N***<sub>buckets</sub>    
...  
and so on.

```c
int Hash2(char *s, int nBuckets) {
    int i;
    unsigned long hashcode;
    hashcode = 0;
    for(i = 0; s[i] != '\0'; i++){
        hashcode = hashcode * Multiplier + s[i];
    }

    return (int) (R - (hashcode % R));
    /* R is a prime number smaller than nBuckets. */
}
```

### **Rehashing**
```mermaid
graph LR
    A[Too Many Entries] --> B[Table Too Full] --> C[***N***<sub>buckets</sub> Increased] --> D[Hash Values Changed] --> E[**Rehash**]
```

In the process of rehashing, **every key must be reentered**.


## **Function Pointers**

### **Normal Function Declaration in C**
```c
/* Function Prototype */

int f(int x);
// or simply
int f(int);

int *fpi(int); // a function that accepts an integer argument and returns an *integer pointer*
```

### **A New Type of Function**
```c
int (*fi)(int);
```
**`fi`** is a pointer variable. It should <u>point to a function</u> that accepts an integer argument and returns an integer.  

> #### **Example**
> ```c
> fi = f;
> x = (*fi)(3); // same as fi(3)
> /* same as f(3) */
> ```

> Consider the following C declaration.  
> **`int (*fp)(const int);`**  
> The meaning of this declaration is as follows.  
> - A variable **fp** is declared.
> - The type of **fp** is a pointer to a function that accepts an integer argument and returns an integer.

> #### **Full Example:**
> ```c
> #include <stdio.h>
> int square(const int), cube(const int);
> 
> main(){
>   int y, x = 5;
>   int (*func)(const int);
>   
>   func = square; y = (*func)(x);
>   printf("Square of %d is %d\n", x, y);
>   func = cube; y = (*func)(x);
>   printf("Cube of %d is %d\n", x, y);
> }
> /* Followed by implementation of `square` and `cube` function */

### **Using `typedef`**

```C
typedef int (*Pfi)(int, float);

Pfi func;
/* This is same as int(*func)(int, float); */
```

> #### **Array of Pointers to Functions**
> ```c
> typedef int (*Pfi)(int, float);
> Pfi x[4];
> ...
> x[2] = f1;
> result = x[2](3, 2.1);
> /* Same as `result = f1(3, 2.1);` */
> void do_zero(void), do_one(void), do_two(void);
>
> typedef void (*Pfv)(void);
> Pfv do_choice[3];
> ...
> do_choice[0] = do_zero;
> do_choice[1] = do_one;
> do_choice[2] = do_two;
>
> display_menu(); scanf("%d", &choice);
> if (0 <= choice && choice <= 2) do_choice[choice]();
> else printf("Unknown selection.\n");

### **Function as Arguments**
We can declare a function with function arguments.
```c
void ppp(int w, int (*f)(const int), char c){
    int x, y;
    ...
    y = f(x);
    ...
}
```
**A legal call would be** `ppp(3, square, 'a');`


## 🛑 **Recommended Exercise: Counting Words**
Make an application program that counts how often a word appears in the input, one word per line. Assume the maximum length of the string will be 80 including '\0'.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtab.h"

int main(void){
    char str[80];
    symtabADT table = EmptySymbolTable();
    scanf("%s", str);

    while(strcmp(str, "***") != 0){
        RecordWord(table, str); scanf("%s", str);
    }
    DisplayWordFrequencies(table);
}

void RecordWord(symtabADT table, char *line){
    int *frequency = (int*) Lookup(table, line);  // need to use a pointer, because the rtype of Lookup is of pointer (void *)
    if (frequency == NULL) {
        frequency = malloc(sizeof(int)); // ⚠️ before assigning a pointer to NULL to a pointer to INT, you need to allocate memory that can handle an integer first.
        *frequency = 1;
        Enter(table, line, frequency);
    }
    else *frequency += 1;
}

int DisplayWordFrequencies(symtabADT table){
    // Can't be done with mere Lookup() and Enter() operations, and with merely those two functions we can't possibly know what entries are there in the table.
    // ⚠️ So, we need to make another function in the header file.
}
```

> ### **A Problem** 🛑
> We can't possibly display word frequencies with just the two basic operations of symtab, because with merely `Lookup()` and `Enter()` operations, we can't possibly know what entries are there in the table.  
> So, we need to make another function in the header file.  
> This function or operation is **`forEachEntryDo(f, table)`**, where **f(key, value)** is a function accepting a key and a value.

```c
/**
 * File: symtab.c
 */

#include <stdlib.h>
#include <string.h>
#include "symbtab.h"

typedef struct cellT {
    char *key;
    void *value;
    struct cellT *next;
} cellT;

struct symtabCDT {
    cellT *buckets[101];
};

typedef void (*symtabFnT)(char *key, void *value);

symtabADT EmptySymbolTable(void){
    symtabADT table = (symtabADT) malloc(sizeof(*table));

    for(int i = 0; i <= 101; i++){
        table->buckets[i] = NULL;
    }

    return table;
}

static cellT* FindCell(cellT* cp, char* key){ // only callable from this file `symtab.c`

    while ((cp != NULL ? strcmp(cp->key, key) != 0 : 0)) {
        cp = cp->next;
    }
    return cp;

}

void Enter(symtabADT table, char *key, void *value){
    int hashCode; cellT *cp;
    hashCode = Hash(key, 101);
    cp = FindCell(table->buckets[hashCode], key);
    if(cp == NULL) { /* ⚠️ New Entry */
        cp = (cellT*) malloc(sizeof(*cp));
        cp->key = (char*)malloc(sizeof(char) * (strlen(key) + 1));
        strcpy(cp->key, key);
        cp->next = table->buckets[hashCode];
        table->buckets[hashCode] = cp;
    }
    cp->value = value;
}

void* Lookup(symtabADT table, char *key){
    cellT *cp = FindCell(table->buckets[Hash(key, 101)], key);
    if (cp == NULL) return NULL;
    return cp->value;
}

void forEachEntryDo(symtabFnT f, symtabADT table){
    for(int i = 0; i < 101; i++){
        for(cellT* cp = table->buckets[i]; cp != NULL; cp = cp->next){
            f(cp->key, cp->value);
        }
    }
}
```

#### **So for, `DisplayWordFrequencies()`**
```c
void DisplayWord(char *key, void *value){
    printf("%s\t%d", key, *(int*)value);
}

void DisplayWordFrequencies(symtabADT table){
    forEachEntryDo(DisplayWord, table);
}
```

## 🛑 **Recommended Exercise: Command Dispatch Tables**
<img src="./Assets/Command_Dispatch_Table.png" alt="Command Dispatch Tables example" />
> 1. We have a number of commands that can be executed.
> 2. We need to initialize the commands first (function -> symbol tables).
> 3. We can execute the command (scanf in `main()`)

```c
typedef void (*commandFnT)(void);
typedef struct {commandFnT fn;} *commandEntryT;

symtabADT commandTable;

/* Make the function for the commands) */

void InitCommandTable{
    commandTable = EmptySymbolTable();
    DefineCommand("clear", ClearCmd);
    DefineCommand("date", DateCmd);
    DefineCommand("dir", DirCmd);
    DefineCommand("vol", VolCmd);
}

void DefineCommand(char *key, commandFnT fn) {
    commandEntryT new_command = (commandEntryT) malloc(sizeof(*new_command));
    new_command->fn = fn;
    Enter(commandTable, key, new_command);
}

void ExecuteCommand(char *key) {
    commandEntryT command_prompted = Lookup(commandTable, key);
    if (command_prompted == NULL) printf("Undefined command!\n");
    else command_prompted->fn();
}
```


<!-- ## 📋 **Lists**

### 🔧 **Operations**
- **Constructing** a list from a head and a tail.
- Obtaining the **head** of a list. *(Always an element)*
- Obtaining the **tail** of a list. *(Always a list)*

### **List's Head and Tail**
1. List with only 1 element: [3]
    > Head: 3  
    > Tail: [] (Empty List)

2. List with no element (empty List): []
    > Head: - (None)  
    > Tail: - (None)

3. List inside a list: [[1, 2], [2, 3, 5]]
    > Head: [1, 2]  
    > Tail: [[2, 3, 5]] -> Tail is ALWAYS A LIST

### **List Header File**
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

### **List Implementation File**
```c
/**
 * File: list.c
 */

#include <stdlib.h> // also defines EXIT_FAILURE
#include "list.h"

struct listCDT {
    listElementT Head;
    listADT Tail;
}

listADT EmptyList(void){
    return NULL;
}

listADT Cons(listElementT Head, listADT Tail){
    listADT list = (listADT) malloc(sizeof(*list));
    list->Head = Head;
    list->Tail = Tail;
    return list;
}

listElementT Head(listADT list){
    if (ListIsEmpty(list)) exit(EXIT_FAILURE);
    return list->Head;
}

listADT Tail(listADT list){
    if (ListIsEmpty(list)) exit(EXIT_FAILURE);
    return list->Tail;
}

int ListIsEmpty(listADT list){
    return list == NULL;
}
```
-->



> ### ⚠️ **Critical Reminder**
> Remember to always **INCLUDE THE LIBRARY** when you are making the implementation file.

---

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

---

## **📏 Expression Tree**

An expression tree is a tree that represents an expression.

<img src="./Assets/ExpressionTree1.png" alt="Expression Tree" />

**Example:**  
<img src="./Assets/ExpressionTree2.png" alt="Expression Tree Example" />

> **Answer:** x - (y * (x / y))

A tree with only one node is also an expression tree, if the node contains non-arithmetic operation symbol.

```c
int Eval(ExprTreeADT t) {
  // ...
  if (Height(t) == 1) return ExprTreeRoot(t);
  // ...
  LHS = Eval(LeftExprSubtree(t));
  RHS = Eval(RightExprSubtree(t));

  op = ExprTreeRott(t);
  return (LHS op RHS);
}
```

### **😯 Operations in Expression Tree**
1. `NodeType`
2. `NodeValue`
3. `NodeOp`

```c
int Eval(ExprTreeADT t) {
  ExprTreeNodeADT N = ExprTreeRoot(t);
  switch (NodeType(N)) {
    case integer: return NodeValue(N);
    case operator: {
      int lhs = Eval(LeftExprSubtree(t));
      int rhs = Eval(RightExprSubtree(t));
      switch (NodeOp(N)) {
        case '+': return lhs + rhs;
        case '-': return lhs - rhs;
        case '*': return lhs * rhs;
        case '/': return lhs / rhs;
      }
    }
  }
}
```

### **🚴 Traversing an Expression Tree**
What we are doing is called an **`in-order` traversal of a tree**.
* We first visit the nodes in the left subtree, using in-order traversal.
* We then visit the root.
* We finally visit the nodes in the right subtree, using in-order traversal.

#### **Example**
<img src="./Assets/TreeTraversalExample.png" />

> **Answer:** h d i b e a j f k c g

### **⏮️ Pre-Order Traversal of a Tree**
* We first visit the root
* We then visit the nodes in the left subtree, using pre-order traversal.
* We finally visit the nodes in the right subtree, using pre-order traversal.

#### **Example**
<img src="./Assets/TreeTraversalExample.png" />

> **Answer:** a b d h i e c f j k g

### **📤 Post-Order Traversal of a Tree**
* We first visit the nodes in the left subtree, using post-order traversal.
* We then visit the nodes in the right subtree, using post-order traversal.

#### **Example:**
<img src="./Assets/TreeTraversalExample2.png" alt="Tree Traversal Example" />

> Answer: C D A E G F B R

### **Implementation**
```h
/* File: ExprTree.h */

#include <stdbool.h>

typedef struct ExprTreeCDT *ExprTreeADT;
typedef struct ExprTreeNodeCDT *ExprTreeNodeADT;
enum nodetype {operator, integer};
typedef enum nodetype NodeTypeT;

ExprTreeNodeADT NewOpNode(char);
ExprTreeNodeADT NewIntNode(int);
NodeTypeT NodeType(ExprTreeNodeADT);
char NodeOp(ExprTreeNodeADT);
int NodeValue(ExprTreeNodeADT);
ExprTreeNodeADT ExprTreeRoot(ExprTreeADT);
ExprTreeADT EmpyExprTree(void);
ExprTreeADT NonemptyExprTree(ExprTreeNodeADT, ExprTreeADT, ExprTreeADT);
bool ExprTreeIsEmpty(ExprTreeADT);
ExprTreeADT LeftExprSubtree(ExprTreeADT);
ExprTreeADT RightExprSubtree(ExprTreeADT);
```

```c
/* File: ExprTree.c */

#include <stdlib.h>
#include "ExprTree.h"

struct ExprTreeNodeCDT {
  NodeTypeT T;
  union {char op; int value;} content;
};

struct ExprTreeCDT {
  ExprTreeNodeADT N;
  ExprTreeADT L, R;
};

ExprTreeNodeADT NewOpNode(char op) {
  ExprTreeNodeADT N = (ExprTreeNodeADT) malloc(sizeof(*N));
  N-> T = operator;
  N->content.op = op;
  return N;
}

ExprTreeNodeADT NewOpNode(int v) {
  ExprTreeNodeADT N = (ExprTreeNodeADT) malloc(sizeof(*N));
  N-> T = operator;
  N->content.value = v;
  return N;
}

NodeTypeT NodeType(ExprTreeNodeADT N) {
  return N->T;
}

char NodeOp(ExprTreeNodeADT N) {
  return N->content.op;
}

int NodeValue(ExprTreeNodeADT N) {
  return N->content.value;
}

ExprTreeNodeADT ExprTreeRoot(ExprTreeADT T) {
  return T->N;
}

ExprTreeADT EmptyExprTree(void) {
  return NULL;
}

ExprTreeADT NonemptyExprSubtree(ExprTreeNodeADT N, ExprTreeADT L, ExprTreeADT R) {
  ExprTreeADT t = malloc(sizeof(*t));
  t->N = N;
  t->L = L;
  t->R = R;
  return t;
}

bool ExprTreeIsEmpty(ExprTreeADT t) {
  return t == NULL;
}

ExprTreeADT LeftExprSubtree(ExprTreeADT t) {
  return t->L;
}

ExprTreeADT RightExprSubtree(ExprTreeADT t) {
  return t->R;
}
```

#### **How to traverse?**
> **Answer:** In-order Traversal