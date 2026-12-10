#include <stdlib.h>
#include <string.h>

#include "board.h"

constexpr uint64_t BOARD_SIZE_LIMIT = (uint64_t)1e6;

static uint32_t* dsu;

static uint32_t
dsuFind(uint32_t i)
{
    if (dsu[i] == i) {
        return i;
    }
    return dsu[i] = dsuFind(dsu[i]);
}

static void
dsuUnite(uint32_t x, uint32_t y)
{
    dsu[x] = dsuFind(dsu[y]);
}

int
libertySetInit(struct LibertySet* liber, uint32_t sz)
{
    /* Initialize size */
    liber->size = sz;

    /* Heap allocate space for data int the set */
    liber->data = malloc(sz * sizeof(uint32_t));
    if (liber->data == nullptr) {
        goto on_data_malloc_error;
    }

    /* Heap allocate space for hash list */
    liber->hash = malloc(sz * sizeof(uint32_t));
    if (liber->hash == nullptr) {
        goto on_hash_malloc_error;
    }

    /* Fill it with the whole board */
    for (uint32_t i = 0; i < sz; ++i) {
        liber->data[i] = i;
        liber->hash[i] = i;
    }

    return 0;

on_hash_malloc_error:
    free(liber->data);

on_data_malloc_error:
    liber->data = nullptr;
    return -1;
}

void
libertySetDestroy(struct LibertySet* liber)
{
    if (liber->data != nullptr) {
        free(liber->hash);
        free(liber->data);
        liber->data = nullptr;
    }
}

int
libertySetHas(struct LibertySet* liber, uint32_t key)
{
    return liber->hash[key] != UINT32_MAX;
}

int
libertySetHasNo(struct LibertySet* liber, uint32_t key)
{
    return liber->hash[key] == UINT32_MAX;
}

void
libertySetInsert(struct LibertySet* liber, uint32_t key)
{
    if (libertySetHas(liber, key)) {
        return;
    }

    /* Push back */
    liber->data[liber->size] = key;
    liber->hash[key] = liber->size;
    ++liber->size;
}

void
libertySetErase(struct LibertySet* liber, uint32_t key)
{
    if (libertySetHasNo(liber, key)) {
        return;
    }

    /* Cache and invalidate hash for `key` */
    uint32_t i = liber->hash[key];
    liber->hash[key] = UINT32_MAX;

    /* Put back into the position for `val` */
    uint32_t back = liber->data[--liber->size];
    liber->data[i] = back;
    liber->hash[back] = i;
}

int
goBoardInit(struct GoBoard* brd, uint32_t num_rows, uint32_t num_cols)
{
    uint64_t sz = (uint64_t)num_rows * num_cols;
    brd->num_rows = num_rows;
    brd->num_cols = num_cols;

    /* Reject if board size exceeds the limit */
    if (sz > BOARD_SIZE_LIMIT) {
        goto on_grid_malloc_error;
    }

    brd->grid = malloc(sz * sizeof(uint8_t));
    if (brd->grid == nullptr) {
        goto on_grid_malloc_error;
    }

    /* Initialize with an empty board */
    memset(brd->grid, 0, sz * sizeof(uint8_t));

    if (libertySetInit(brd->liberty_set[0], sz) != 0) {
        goto on_liberty_white_init_error;
    }
    if (libertySetInit(brd->liberty_set[1], sz) != 0) {
        goto on_liberty_black_init_error;
    }

    dsu = malloc(sz * sizeof(uint32_t));
    if (dsu == nullptr) {
        goto on_dsu_malloc_error;
    }

    /* Initialize with `dsu[i] = i` */
    for (uint32_t i = 0; i < sz; ++i) {
        dsu[i] = i;
    }

    return 0;

on_dsu_malloc_error:
    dsu = nullptr;
    free(brd->liberty_set[1]);

on_liberty_black_init_error:
    brd->liberty_set[1] = nullptr;
    free(brd->liberty_set[0]);

on_liberty_white_init_error:
    brd->liberty_set[0] = nullptr;
    free(brd->grid);

on_grid_malloc_error:
    brd->grid = nullptr;
    return -1;
}

void
goBoardDestroy(struct GoBoard* brd)
{
    if (brd->grid != nullptr) {
        free(dsu);
        free(brd->liberty_set[1]);
        free(brd->liberty_set[0]);
        free(brd->grid);
        brd->grid = nullptr;
    }
}

int
goBoardSameBlock(struct GoBoard* brd, struct Coord crd_1, struct Coord crd_2)
{
    uint32_t p1 = crd_1.x + crd_1.y * brd->num_cols;
    uint32_t p2 = crd_2.x + crd_2.y * brd->num_cols;

    if (brd->grid[p1] != brd->grid[p2]) {
        return 0;
    }

    return dsu[p1] == dsu[p2];
}

static void
connectStone(struct GoBoard* brd, uint8_t player, uint8_t opp, uint32_t pos, uint32_t adj_pos)
{
    if (brd->grid[adj_pos] == EMPTY) {
        libertySetErase(brd->liberty_set[opp], adj_pos);
        libertySetInsert(brd->liberty_set[player], adj_pos);
    } else if (brd->grid[adj_pos] == player) {
        dsuUnite(pos, adj_pos);
    }
}

int
goBoardPlaceStone(struct GoBoard* brd, uint8_t player, struct Coord crd)
{
    uint32_t pos = crd.x + crd.y * brd->num_cols;

    if (brd->grid[pos] != EMPTY) {
        return -1;
    }

    uint8_t opp = opponent(player);

    /* Place the stone */
    brd->grid[pos] = player;
    libertySetErase(brd->liberty_set[opp], pos);

    /* Connect to adjacent stones */
    if (crd.x != 0) {
        connectStone(brd, player, opp, pos, pos - 1);
    }
    if (crd.x != brd->num_cols) {
        connectStone(brd, player, opp, pos, pos + 1);
    }
    if (crd.y != 0) {
        connectStone(brd, player, opp, pos, pos - brd->num_cols);
    }
    if (crd.y != brd->num_rows) {
        connectStone(brd, player, opp, pos, pos + brd->num_cols);
    }

    return 0;
}

