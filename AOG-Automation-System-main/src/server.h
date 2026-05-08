#ifndef SERVER_H
#define SERVER_H

#include "core.h"
#include "indexing.h"
#include "structures.h"

void start_server(DynArray *inventory, HashTable *ht, AVLNode *avl_root, MaxHeap *heap, Graph *graph, int port);

#endif // SERVER_H

