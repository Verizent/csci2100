## **👴 Priority Queue**

### **🚴 Operations**
1. **Priority Enqueue:** Inserts a new element at an appropriate position of a priority queue
2. **Priority Dequeue:** Deletes and returns one element in a priority queue, which is always the element with the **smallest priority.**

### **Defining a Priority Queue ADT**
```h
/* File: PriorityQueue.h */
#include <stdbool.h>

typedef struct priorityQueueCDT *priorityQueueADT;
typedef int pQueueElementT;

priorityQueueADT EmptyPriorityQueue(void); // creates a new, empty, priority queue that we can use.
void PriorityEnqueue(priorityQueueADT, pQueueElementT);
pQueueElementT PriorityDequeue(priorityQueueADT);
vool PriorityQueueIsEmpty(priorityQueueADT);
```

### **Partially Ordered Tree**
We use a **partially ordered tree** to implement a priority queue.
- The trees are as symmetrical as possible: lengths of different paths differ by at most one. (Balanced)
- **A parent's key is always smaller than its children's.** (Therefore, the smallest key is always at the root.)

### **Node Deletion**
- Delete root and take the right most node in the bottom level as the new root
- Compare the new root with its child and swap with the child lesser than the root and the most less.
- Do the comparison to the demoted node with its child again.

<img src="./Assets/PriorityQueueInsertionDeletion.jpg" alt="Priority Queue Insertion and Deletion" />

### **Complexity**
1. Enqueue: O(log(n))
2. Dequeue: O(log(n))

### **Heap**
We use a heap array to implement priority queue.
#### **Heap Sort**
Heap sort means sorting a heap. The complexity is O(n log(n)).

### **Priority Queue's Implementation**
```c
/* File: priorityQueue.c */

#include "priorityQueue.h"
#include <stdbool.h>
#include <stdlib.h>

struct priorityQueueCDT {
  pQueueElementT heap[1000];
  int numOfElem;
};

/**
 * ⚠️⚠️⚠️
 * Parent of node pQ->heap[n] is node pQ->heap[(n-1)/2].
 * Left child of node pQ->heap[n] is node pQ->heap[2*n + 1].
 * Right child of node pQ->heap[n] is node pQ->heap[2*n + 2].
 */

priorityQueueADT EmptyPriorityQueue() {
  priorityQueueADT pQ;
  pQ = (priorityQueueADT) malloc(sizeof(*pQ));
  pQ->numOfElem = 0;
  return pQ;
}
```

#### **Priority Enqueue**
<img src="./Assets/PriorityEnqueueHoleTechnique.png" alt="Priority Enqueue Hole Technique" />

```c
/* in  priorityQueue.c */

void PriorityEnqueue(priorityQueueADT pQ, pQueueElementT X) {
  int hole;
  for (hole = (pQ->numOfElem)++; hole != 0 /* ⚠️ */ && pQ->heap[(hole - 1)/2] > X; hole = (hole - 1)/2) {
    pQ->heap[hole] = pQ->heap[(hole - 1)/2];
  }
  pQ->heap[hole] = X;
}

```

#### **Priority Dequeue**
<img src="./Assets/PriorityDequeueHoleTechnique.png" alt="Priority Dequeue Hole Technique" />

```c
/* in priorityQueue.c */
// ⚠️⚠️⚠️⚠️⚠️⚠️⚠️⚠️⚠️⚠️
pQueueElementT PriorityDequeue(priorityQueueADT pQ) {
  if (PriorityQueueIsEmpty(pQ)) exit(EXIT_FAILURE);
  pQueueElementT rvalue = pQ->heap[0];
  pQueueElementT v = pQ->heap[--pQ->numOfElem];
  int child;
  for (int hole = 0; 2*hole + 1 < pQ->numOfElem; hole = child) {
    child = 2*hole + 1;
    if (child + 1 < pQ->numOfElem && pQ->heap[child+1] < pQ->heap[child]) child++;
    if (v > pQ->heap[child]) pQ->heap[hole] = pQ->heap[child]
    else break;
  }
  pQ->heap[hole] = v;
  return result;
}
```

---

## **Disjoint-Sets**

### **Operations**
1. Union
2. Find

