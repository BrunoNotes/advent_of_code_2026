#define BN_IMPLEMENTATION
#include <bn.h>

u64 getDistanceTravel(String program) {
    String waypoints = strLit("roygbv");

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
    String waypoints = strLit("roygbv");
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

    assert(getDistanceTravel(strLit("obbvb")) == 16);
    assert(getDistanceTravel(strLit("roygbv")) == 11);
    assert(getDistanceTravel(strLit("vbgyor")) == 30);
    assert(getDistanceTravel(strLit("vvvvvv")) == 35);

    FILE* file = bn_fileOpen(strLit("day2/input.txt"), BN_FileMode_Read);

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

    assert(getRearrengedDistance(strLit("rybryb"), &allocator) == 32);
    assert(getRearrengedDistance(strLit("vrvbvg"), &allocator) == 33);
    assert(getRearrengedDistance(strLit("groovyyoyo"), &allocator) == 55);
    assert(getRearrengedDistance(strLit("roygbvroygbvroygbv"), &allocator) == 103);

    bn_logInfof("result 2: %d", getRearrengedDistance(program, &allocator));

    bn_fileClose(file);
    return 0;
}
