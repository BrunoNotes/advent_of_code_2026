#define BN_IMPLEMENTATION
#include <bn.h>

u64 getDistanceTravel(String program) {
    String waypoints = stringLit("roygbv");

    // bn_logInfof(
    //     "waypoints: %.*s | program: %.*s", stringFmt(waypoints),
    //     stringFmt(program)
    // );

    u64 pos = 0;
    for (u32 i = 0; i < program.length; i++) {
        for (u64 dist = 1; dist <= waypoints.length; dist++) {
            if (program.ptr[i] ==
                waypoints.ptr[(pos + dist) % waypoints.length]) {
                // bn_logDebugf(
                //     "program: %c | waypoint: %c | pos: %d | dist: %d | length: "
                //     "%d | modulo: %d",
                //     program.ptr[i],
                //     waypoints.ptr[(pos + dist) % waypoints.length], pos, dist,
                //     waypoints.length, (pos + dist) % waypoints.length
                // );
                pos += dist;
                break;
            }
        }
    }

    return pos;
}

u64 getColorDistance(char c) {
    String waypoints = stringLit("roygbv");
    for (u32 i = 0; i < waypoints.length; i++) {
        if (c == waypoints.ptr[i])
            return i == 0 ? waypoints.length : i;
    }
    return 0;
}

static int cmpString(const void* a, const void* b) {
    const char* x = (const char*)a;
    const char* y = (const char*)b;

    u64 x_dist = getColorDistance(*x);
    u64 y_dist = getColorDistance(*y);

    if (x_dist != y_dist)
        return x_dist > y_dist ? -1 : 1;
    return 0;
}

u64 getRearrengedDistance(String program, BN_Allocator* allocator) {
    char* buf = bn_allocPushArray(allocator, char, program.length + 1);
    memcpy(buf, program.ptr, program.length);
    buf[program.length] = '\0';

    qsort(buf, program.length, sizeof(char), cmpString);
    u64 result = getDistanceTravel((String){buf, program.length});

    bn_allocatorFree(allocator, buf);
    return result;
}

int main(void) {
    BN_Allocator allocator = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_HeapAllocator,
    });

    assert(getDistanceTravel(stringLit("obbvb")) == 16);
    assert(getDistanceTravel(stringLit("roygbv")) == 11);
    assert(getDistanceTravel(stringLit("vbgyor")) == 30);
    assert(getDistanceTravel(stringLit("vvvvvv")) == 35);

    FILE* file = fopen("day2/input.txt", "r");

    if (file == NULL) {
        bn_logError("Could not open file");
        return 1;
    }

    BN_stringBuilder sb = NULL;

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        bn_stringBuilderAppendf(&sb, &allocator, "%s ", line);
    }

    String program = bn_stringBuilderToString(&sb);

    bn_logInfof("result: %d", getDistanceTravel(program));

    assert(getRearrengedDistance(stringLit("rybryb"), &allocator) == 32);
    assert(getRearrengedDistance(stringLit("vrvbvg"), &allocator) == 33);
    assert(getRearrengedDistance(stringLit("groovyyoyo"), &allocator) == 55);
    assert(getRearrengedDistance(stringLit("roygbvroygbvroygbv"), &allocator) == 103);

    bn_logInfof("result 2: %d", getRearrengedDistance(program, &allocator));

    fclose(file);
    return 0;
}
