#include "tree.h"
#include<stdio.h>

void print_node (Node *node) {
	if (node == NULL) return;

	printf("Address: %p\n", node->value->address); 
	printf("Next: %p\n", node->next);
	printf("Previous: %p\n", node->prev);
	print_node(node->left);
	print_node(node->right);
}

Tree *new_tree () {
	Tree *tree = (Tree *)malloc(sizeof(Tree));
	tree->root = NULL;
	tree->first = NULL;
	return tree;
}

Node *rotate_left (Node *root) {
	if (root == NULL) return root;

	Node *r = root->right;
	Node *B = r->left;

	r->left = root;
	root->right = B;

	return r;
}

Node *rotate_right (Node *root) {
	if (root == NULL) return root;

	Node *l = root->left;
	Node *B = l->right;

	l->right = root;
	root->left = B;

	return l;
}

static int height(Node *node) {
	return node != NULL ? node->height : 0;
}

static void rectify_height(Node *node) {
	int lh = height(node->left), rh = height(node->right);
	node->height = 1 + (lh > rh ? lh : rh);
}

static Node *rebalance (Node *node) {
	rectify_height(node);
	int diff = height(node->left) - height(node->right);

	if (diff > 1) {
		if (height(node->left->left) < height(node->left->right)) node->left = rotate_left(node->left);
		return rotate_right(node);
	}

	if (diff < -1) {
		if (height(node->right->right) < height(node->right->left)) node->right = rotate_right(node->right);
		return rotate_left(node);
	}
	
	return node;
}

Node *insertcore (Node *root, Entry *value, Node *last_left, Node* last_right, Node **first) {
	if (root == NULL) {
		Node *leaf = (Node *)malloc(sizeof(Node));
		leaf->value = value;
		leaf->left = NULL;
		leaf->right = NULL;
		leaf->next = last_left;
		leaf->prev = last_right;
		leaf->height = 1;

		if (last_left != NULL) last_left->prev = leaf;
		if (last_right != NULL) last_right->next = leaf;

		// We never took a right
		if (last_right == NULL) {
			(*first) = leaf;
		}

		return leaf;
	}

	if (value->address < root->value->address) {
		root->left = insertcore(root->left, value, root, last_right, first);
	} else if (value->address > root->value->address) {
		root->right = insertcore(root->right, value, last_left, root, first);
	} else {
		// This case cannot happen per `malloc` guarantees
	}

	return root;
}

Tree *insert (Tree *tree, Entry *value) {
	Node *first = tree->first;
	tree->root = insertcore(tree->root, value, NULL, NULL, &first);	
	tree->first = first;
	tree->root = rebalance(tree->root);
	return tree;
}

Entry *searchcore (Node *root, uintptr_t addr) {
	if (root == NULL) {
		return NULL;
	}

	if (addr < root->value->address) {
		return searchcore(root->left, addr);
	} else if (addr >= root->value->address + root->value->meta.size) {
		return searchcore(root->right, addr);
	} else {
		return root->value;
	}
}

Entry *search (Tree *tree, uintptr_t addr) {
	return searchcore(tree->root, addr);
}

Node *deletecore (Node *root, Entry *value, Node **first, bool swapped) {
	if (root == NULL) {
		return root;
	}
	
	if (value->address < root->value->address) {
		root->left = deletecore(root->left, value, first, swapped);
	} else if (value->address > root->value->address) {
		root->right = deletecore(root->right, value, first, swapped);
	} else {
		 if (swapped) {
			// ASSUME: All of the relationships/connections have been re-ordered correctly

			if (root->left == NULL) {
				Node *tmp = root->right;
				free(root);
				return tmp;
			}

			if (root->right == NULL) {
				Node *tmp = root->left;
				free(root);
				return tmp;	
			}
		 } else {
			if (root->left == NULL) {
				if (root->prev != NULL) root->prev->next = root->next; else (*first) = root->next;
				if (root->next != NULL) root->next->prev = root->prev;

				Node *tmp = root->right;
				free(root->value);
				free(root);
				return tmp;
			}

			if (root->right == NULL) {
				// TODO: the `root->prev == NULL` branch should be impossible here because this node has a left branch which means
				// there should ALWAYS be a `root->prev` but, fuck it -- we ball;
				if (root->prev != NULL) root->prev->next = root->next; else (*first) = root->next;
				if (root->next != NULL) root->next->prev = root->prev;

				Node *tmp = root->left;
				free(root->value);
				free(root);
				return tmp;	
			}

			// NOTE: implicitly, root->next is not NULL in this case
			Entry *old = root->value;
			root->value = root->next->value;
			root->next = root->next->next;
			if (root->next != NULL) root->next->prev = root;

			free(old);

			root->right = deletecore(root->right, root->value, first, true);
		 }
	}

	return root;
}

Tree *delete (Tree *tree, Entry *value) {
	Node *first = tree->first;
	tree->root = deletecore(tree->root, value, &first, false);
	tree->first = first;
	tree->root = rebalance(tree->root);
	return tree;
}

void free_treecore (Node *root) {
	if (root == NULL) {
		return;
	}

	if (root->left == NULL && root->right == NULL) {
		free(root->value);
		free(root);
		return;
	}	

	free_treecore(root->left);
	free_treecore(root->right);
	free(root->value);
	free(root);
}

void free_tree (Tree *tree) {
	// This will free tree->first too
	free_treecore(tree->root);
	free(tree);
}
