#include "hashmap.h"

HashMap hm_init() {
	HashNode **buckets = (HashNode **)malloc(sizeof(HashNode *) * (2 << 16));

	return (HashMap){
		.size = 0,
		.buckets = buckets,
		.end = NULL
	};
}

void hm_free(HashMap hash_map) {}

void hm_add(HashMap hash_map, void *key, void *value) {}

HashNode *hm_get_iterator (HashMap hash_map) {
	return NULL;
}

HashNode *hm_iterator_next (HashNode *node) {
	return NULL;
}

bool hm_iterator_has_next (HashNode *node) {
	return false;
}

