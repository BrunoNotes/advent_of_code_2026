#define BN_IMPLEMENTATION
#include <bn.h>

typedef struct {
    i32 number;
    i32 count;
} Item;

static int cmpItemsByCount(const void* a, const void* b) {
    const Item* x = (const Item*)a;
    const Item* y = (const Item*)b;
    // if (x->count != y->count) // first part
    //     return x->count > y->count ? -1 : 1;
    if (x->count != y->count) // second part
        return x->count < y->count ? -1 : 1;
    return 0;
}

int main(void) {
    BN_Allocator allocator = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_HeapAllocator,
    });

    FILE* file = fopen("day1/input.txt", "r");

    if (file == NULL) {
        // bn_logInfo("Could not open file");
        bn_logError("Could not open file");
        return 1;
    }

    bn_array(i32) numbers = NULL;
    bn_arrayInit(numbers, &allocator);

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        i32 num = (i32)strtol(line, NULL, 10);
        bn_arrayAppend(numbers, num);
    }

    BN_HashTable freq = bn_htInit();
    for (usize i = 0; i < bn_arrayLength(numbers); i++) {
        char key[16];
        usize key_len = (usize)snprintf(key, sizeof(key), "%d", numbers[i]);
        String key_str = (String){
            key, key_len
        }; // not using stringLit() because it is not null terminated

        Item* found = (Item*)bn_hashTableGet(&freq, key_str);
        if (found != NULL) {
            // if it found on the hashtable, only increment the quantity
            found->count++;
            continue;
        }

        // if it does not found, add it
        Item* item = bn_allocPushStruct(&allocator, Item);
        item->number = numbers[i];
        item->count = 1;

        bn_hashTableAppend(&freq, key_str, item, &allocator);
    }

    // flatten the table into an array
    bn_array(Item) items = NULL;
    bn_arrayInit(items, &allocator);
    for (usize i = 0; i < freq.capacity; i++) {
        if (freq.items[i].key.ptr != NULL) {
            bn_arrayAppend(items, *(Item*)freq.items[i].value);
        }
    }

    // sort array
    qsort(items, bn_arrayLength(items), sizeof(Item), cmpItemsByCount);

    i32 result = 1;
    for (i32 i = 0; i < 3; i++) {
        printf("%d : %d\n", items[i].number, items[i].count);
        result *= items[i].number;
    }
    printf("%d\n", result);

    bn_hashTableFree(&freq, &allocator);
    bn_arrayFree(items);
    bn_arrayFree(numbers);
    fclose(file);
    bn_destroyAllocator(&allocator);
    return 0;
}
