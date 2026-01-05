/**
 * File: AVLTree.h
 */

#include <stdlib.h>
#include <stdbool.h>

typedef struct AVLTreeCDT *AVLTreeADT;
typedef struct TreeNodeCDT *TreeNodeADT;

#define SpecialErrNode (TreeNodeADT) NULL

AVLTreeADT NonEmptyAVLTree(TreeNodeADT, AVLTreeADT, AVLTreeADT);
AVLTreeADT EmptyAVLTree(void);
AVLTreeADT LeftAVLSubtree(AVLTreeADT);
AVLTreeADT RightAVLSubtree(AVLTreeADT);
TreeNodeADT AVLRoot(AVLTreeADT);
bool AVLTreeIsEmpty(AVLTreeADT);

TreeNodeADT NewTreeNode(char*, int);
char* GetNodeKey(TreeNodeADT);
int GetNodeData(TreeNodeADT);

AVLTreeADT FindMinNode(AVLTreeADT);
AVLTreeADT DeleteNode(AVLTreeADT, char*);
