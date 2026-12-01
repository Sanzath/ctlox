#include "common.h"

#include "chunk.h"
#include "debug.h"
#include "vm.h"

#include <stdio.h>

int main(int argc, char* argv[]) {
    VM vm;
    initVM(&vm);

    Chunk chunk;
    initChunk(&chunk);

    int constant = addConstant(&chunk, 1.2);
    writeChunk(&chunk, OP_CONSTANT, 123);
    writeChunk(&chunk, constant, 123);

    writeChunk(&chunk, OP_RETURN, 123);

    disassembleChunk(&chunk, "test chunk");

    printf("\n\n");
    interpret(&vm, &chunk);

    freeChunk(&chunk);
    freeVM(&vm);

    return 0;
}