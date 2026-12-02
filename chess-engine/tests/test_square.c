#include <assert.h>
#include <string.h>

#include "engine/board.h"

int main(void)
{
    char location[3];

    Board board;
    board_reset(&board);

    assert(turn_squareLoc_to_idx("a1") == 0);
    assert(turn_squareLoc_to_idx("h1") == 7);
    assert(turn_squareLoc_to_idx("a3") == 16);
    assert(turn_squareLoc_to_idx("e4") == 28);
    assert(turn_squareLoc_to_idx("a8") == 56);
    assert(turn_squareLoc_to_idx("h8") == 63);
    assert(turn_squareLoc_to_str(63, location) == location);
    assert(strcmp(location, "h8") == 0);

    assert(turn_squareLoc_to_idx(NULL) == -1);
    assert(turn_squareLoc_to_idx("") == -1);
    assert(turn_squareLoc_to_idx("a") == -1);
    assert(turn_squareLoc_to_idx("a33") == -1);
    assert(turn_squareLoc_to_idx("E4") == -1);
    assert(turn_squareLoc_to_idx("i3") == -1);
    assert(turn_squareLoc_to_idx("a9") == -1);
    assert(turn_squareLoc_to_str(-1, location) == NULL);
    assert(turn_squareLoc_to_str(SQUARE_COUNT, location) == NULL);
    assert(turn_squareLoc_to_str(0, NULL) == NULL);

    for (int idx = 0; idx < SQUARE_COUNT; ++idx)
    {
        assert(turn_squareLoc_to_str(idx, location) == location);
        assert(turn_squareLoc_to_idx(location) == idx);
    }

    return 0;
}
