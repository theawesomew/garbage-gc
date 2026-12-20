#ifndef HASH_MAP
#define

typedef struct HashNode {

} HashNode;

typedef struct HashMap {
	int size;
	HashNode **buckets;
	HashNode *end;
} HashMap;

HashMap hm_init();
void hm_free(HashMap hash_map);
void hm_add(HashMap hash_map, void *key, void *value);
HashNode *hm_get_iterator (HashMap hash_map); 
HashNode *hm_iterator_next (HashNode *node); 
bool hm_iterator_has_next (HashNode *node); 
#endif
