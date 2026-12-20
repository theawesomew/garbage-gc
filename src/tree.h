#ifndef TREE
#define TREE

#include "shared.h"

#include<stdint.h>

typedef struct Node {
	Entry *value;
	int height;
	struct Node *left, *right, *next, *prev;
} Node;

typedef struct Tree {
	struct Node *root;
	struct Node *first;
} Tree;

Tree *new_tree();
Tree *insert (Tree *tree, Entry *value);
Entry *search (Tree *tree, uintptr_t addr);
Tree *delete (Tree *tree, Entry *value);
void free_tree(Tree *tree);

#endif
