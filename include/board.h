#if !defined(GO_BOARD_H)
#define GO_BOARD_H

#if defined(__cplusplus)
extern "C" {
#endif

#include <stdint.h>

// Grid states
constexpr uint8_t WHITE = 0;
constexpr uint8_t BLACK = 1;
constexpr uint8_t EMPTY = 2;

inline static uint8_t
opponent(uint8_t player)
{
    return player ^ 1;
}

struct Coord
{
    uint32_t x, y;
}; // struct GoCoord

struct LibertySet
{
    uint32_t* data;
    uint32_t* hash;
    uint32_t  size;
}; // struct LibertySet

struct GoBoard
{
    uint8_t*           grid;
    uint32_t           num_rows;
    uint32_t           num_cols;
    struct LibertySet* liberty_set[2];
}; //struct GoBoard

/**
 * @brief Constructor of the liberty set.
 * @param liber: pointer to the liberty set to be constructed
 * @param sz: size of the liberty set
 * @return 0 on success, negative integer on failure
 */
int
libertySetInit(struct LibertySet* liber, uint32_t sz);

/**
 * @brief Destructor of the liberty set.
 * @param liber: pointer to the liberty set to be destructed
 */
void
libertySetDestroy(struct LibertySet* liber);

/**
 * @brief Query the liberty set of having the specified key.
 * @param liber: pointer to the liberty set
 * @param key: the specified key
 * @return 1 if it has the key, 0 otherwise
 */
int
libertySetHas(struct LibertySet* liber, uint32_t key);

/**
 * @brief Query the liberty set of not having the specified key.
 * @param liber: pointer to the liberty set
 * @param key: the specified key
 * @return 1 if it does not have the key, 0 otherwise
 */
int
libertySetHasNo(struct LibertySet* liber, uint32_t key);

/**
 * @brief Insert a key into the liberty set.
 * @param liber: pointer to the liberty set to be inserted
 * @param key: the key to insert
 */
void
libertySetInsert(struct LibertySet* liber, uint32_t key);

/**
 * @brief Erase a key from the liberty set.
 * @param liber: pointer to the liberty set to erase from
 * @param key: the key to be erased
 */
void
libertySetErase(struct LibertySet* liber, uint32_t key);

/**
 * @brief Constructor of the Go board.
 * @param brd: pointer to the Go board to be constructed
 * @param num_rows: number of rows in the board
 * @param num_cols: number of columns in the board
 * @return 0 on success, negative integer on failure
 */
int
goBoardInit(struct GoBoard* brd, uint32_t num_rows, uint32_t num_cols);

/**
 * @brief Destructor the Go board.
 * @param brd: pointer to the Go board to be destructed
 */
void
goBoardDestroy(struct GoBoard* brd);

/**
 * @breif Query two coordinates of in the same block.
 * @param brd: pointer to the Go board
 * @param crd_1: the first coordinate
 * @param crd_2: the second coordinate
 * @return 1 if they are in the same block, 0 otherwise
 */
int
goBoardSameBlock(struct GoBoard* brd, struct Coord crd_1, struct Coord crd_2);

/**
 * @brief Place a stone of the specified player at the specified coordinate.
 * @param brd: pointer to the Go board
 * @param player: player of the current round
 * @param crd: coordinate to place stone
 * @return 1 on success, 0 on failure
 */
int
goBoardPlaceStone(struct GoBoard* brd, uint8_t player, struct Coord crd);

#if defined(__cplusplus)
} // extern "C"
#endif

#endif // GO_BOARD_H

