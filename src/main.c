#include "board.h"

int
main(int num_args, char** args)
{
    struct GoBoard b;
    goBoardInit(&b, 100, 100);
    goBoardDestroy(&b);
    return 0;
}

