#include <stdlib.h>
#include <string.h>
#include "AVLTree.h"

struct TreeNodeCDT {
  char *key;
  int data;
};

struct AVLTreeCDT {
  TreeNodeADT rt;
  AVLTreeADT lst;
  AVLTreeADT rst;
};


TreeNodeADT FindMinNode(AVLTreeADT t) {
  if (AVLTreeIsEmpty(t)) return SpecialErrNode;
  if (AVLTreeIsEmpty(LeftAVLSubtree(t))) return AVLRoot(t);

  return FindMinNode(LeftAVLSubtree(t));
}


// DeleteNode cases:
// Its not the root
// Its the root

AVLTreeADT DeleteNode(AVLTreeADT t, char* k) {
  if (AVLTreeIsEmpty(t)) exit(EXIT_FAILURE);

  int sign = strcmp(k, GetNodeKey(AVLRoot(t)));

  if (sign < 0) return NonEmptyAVLTree(AVLRoot(t), DeleteNode(LeftAVLSubtree(t), k), RightAVLSubtree(t));

  if (sign > 0) return NonEmptyAVLTree(AVLRoot(t), LeftAVLSubtree(t), DeleteNode(RightAVLSubtree(t), k));

  if (!AVLTreeIsEmpty(LeftAVLSubtree(t)) && !AVLTreeIsEmpty(RightSubtree(t))) {
    TreeNodeADT new_root =  FindMinNode(RightAVLSubtree(t));
    return NonEmptyAVLTree(new_root, LeftAVLSubtree(t), DeleteNode(RightAVLSubtree(t), GetNodeKey(new_root)));
  }

  return (AVLTreeIsEmpty(LeftAVLSubtree(t))) ? RightAVLSubtree(t) : LeftAVLSubtree(t);
}

AVLTreeADT LeftRotate(AVLTreeADT t) {
  AVLTreeADT RSubTree = RightAVLSubtree(t);
  AVLTreeADT NewLSubtree = NonEmptyAVLTree(AVLRoot(t), LeftAVLSubtree(t), LeftAVLSubtree(RSubTree));

  return NonEmptyAVLTree(AVLRoot(RSubTree), NewLSubtree, RightAVLSubtree(RSubTree));
}

AVLTreeADT RightRotate(AVLTreeADT t) {
  AVLTreeADT LSubTree = LeftAVLSubtree(t);
  // return NonEmptyAVLTree();
}

AVLTreeADT LeftRightRotate(AVLTreeADT t) {
  AVLTreeADT t1 = NonEmptyAVLTree(AVLRoot(t), LeftRotate(LeftAVLSubtree(t)), RightAVLSubtree(t));

  return RightRotate(t1);
}

static int AVLTreeHeight(AVLTreeADT t) {
  if (AVLTreeIsEmpty(t)) return 0;
  int height_right = AVLTreeHeight(RightAVLSubtree(t));
  int height_left = AVLTreeHeight(LeftAVLSubtree(t));

  return 1 + ((height_right > height_left) ? height_right : height_left);
}

AVLTreeADT InsertNode(TreeNodeADT n, AVLTreeADT t) {
  if (AVLTreeIsEmpty(t)) return NonEmptyAVLTree(n, EmptyAVLTree(), EmptyAVLTree());

  int sign = strcmp(GetNodeKey(n), GetNodeKey(AVLRoot(t)));

  if (sign == 0) return NonEmptyAVLTree(n, LeftAVLSubtree(t), RightAVLSubtree(t));

  if (sign < 0) {
    AVLTreeADT NewTree = NonEmptyAVLTree(AVLRoot(t), InsertNode(n, LeftAVLSubtree(t)), RightAVLSubtree(t));
    if (AVLTreeHeight(LeftAVLSubtree(NewTree)) - AVLTreeHeight(RightAVLSubtree(NewTree)) == 2) {
      return (strcmp(GetNodeKey(n), GetNodeKey(AVLRoot(LeftAVLSubtree(NewTree)))) < 0) ? RightRotate(NewTree) : LeftRightRotate(NewTree);
    }
    return NewTree;
  }

  if (sign > 0) {
    AVLTreeADT NewTree = NonEmptyAVLTree(AVLRoot(t), LeftAVLSubtree(t), InsertNode(n, RightAVLSubtree(t)));
    if (AVLTreeHeight(RightAVLSubtree(NewTree)) - AVLTreeHeight(LeftAVLSubtree(NewTree)) == 2) 
      return (strcmp(GetNodeKey(n), GetNodeKey(AVLRoot(RightAVLSubtree(NewTree)))) > 0) ? LeftRotate(NewTree) : RightLeft(NewTree);
    return NewTree;
  }
}