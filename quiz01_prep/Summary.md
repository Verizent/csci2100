# 📚 CSCI2100 Quiz 1 Summary Notes

<div align="center">

**Data Structures**  
*Department of Computer Science and Engineering*  
*The Chinese University of Hong Kong*  

**Academic Year**: 2024/2025 Winter Term  
**Purpose**: Quiz 1 Preparation

</div>

---

## 🎯 Table of Contents
- [Pointers in C](#-pointers-in-c)
- [Structures in C](#-structures-in-c)
- [Stack](#-stack)
- [Queue](#-queue)
- [Symbol Table](#-symbol-tables)
- [Function Pointers](#function-pointers)
- [Recommended Exercise: Counting Words](#-recommended-exercise-counting-words)
- [Recommended Exercise: Command Dispatch Tables](#-recommended-exercise-command-dispatch-tables)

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

*📝 Note: Remember to always `free()` dynamically allocated memory to prevent memory leaks.*
