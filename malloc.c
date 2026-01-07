#define _GNU_SOURCE
#include <stdlib.h>
#include <sys/mman.h>
#include <stdio.h>

typedef struct block {
    size_t size;        // user payload size
    int free;           // 1 = free, 0 = used
    struct block *next; // next block in linked list
} block_t;

block_t *head = NULL;

block_t *find_free_block(size_t size) ;

block_t *find_free_block(size_t size) ;


void *custom_malloc(size_t size);

void custom_free(void *ptr) ;



block_t * request_memory(size_t size) {
        size_t total_size = sizeof(block_t) + size; // we request memory for metadata+size.
        void *ptr = mmap(NULL, total_size,
                     PROT_READ | PROT_WRITE,
                     MAP_PRIVATE | MAP_ANON,
                     -1, 0);
        
    if (ptr == MAP_FAILED)
        return NULL;
    
        block_t *block = (block_t *)ptr;

    block->free = 0;
    block->next = NULL;
    block->size = size;
    
    return block;
}


block_t * find_free_block(size_t size) {

block_t * block = head;
while (block){
    if (block->free && block->size >= size  ){
    return block;
    }
    block = block->next;
}
return NULL;
}


void * custom_malloc(size_t size){
if (size == 0) return NULL;

block_t * block = find_free_block(size);
if (block){
    block->free = 0;

}
else {
    block_t *new_block = request_memory(size);
    if (!new_block) return NULL;

    if (!head){
        head = new_block ;
    }
    else{
            block_t *last = head;
            while (last->next) last = last->next;
            last->next = new_block;
    }
    block = new_block;

}
return (void *)(block + 1);

}
void custom_free(void *ptr) {
    if (!ptr) return;
    block_t *block = (block_t *)ptr - 1;
    block->free = 1;

}

void print_heap() {
    block_t *curr = head;
    printf("Heap blocks:\n");
    while (curr) {
        printf(" %p: size=%zu free=%d next=%p\n",
               curr, curr->size, curr->free, curr->next);
        curr = curr->next;
    }
    printf("\n");
}



int main() {
int *a = custom_malloc(sizeof(int));
int *b = custom_malloc(sizeof(int));

*a = 42;
*b = 99;

printf("a=%d, b=%d\n", *a, *b);

print_heap();

custom_free(a);
custom_free(b);

print_heap();

return 0;
}