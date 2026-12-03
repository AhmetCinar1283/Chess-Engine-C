#undef NDEBUG

#include <assert.h>
#include <string.h>

#include "engine/board.h"

int main(void)
{
    char location[3];

    Board board;
    board_reset(&board);

    assert(square_from_name("a1") == 0);
    assert(square_from_name("h1") == 7);
    assert(square_from_name("a3") == 16);
    assert(square_from_name("e4") == 28);
    assert(square_from_name("a8") == 56);
    assert(square_from_name("h8") == 63);
    assert(square_to_name(63, location) == location);
    assert(strcmp(location, "h8") == 0);

    assert(square_from_name(NULL) == NO_SQUARE);
    assert(square_from_name("") == NO_SQUARE);
    assert(square_from_name("a") == NO_SQUARE);
    assert(square_from_name("a33") == NO_SQUARE);
    assert(square_from_name("E4") == NO_SQUARE);
    assert(square_from_name("i3") == NO_SQUARE);
    assert(square_from_name("a9") == NO_SQUARE);
    assert(square_to_name(NO_SQUARE, location) == NULL);
    assert(square_to_name(SQUARE_COUNT, location) == NULL);
    assert(square_to_name(0, NULL) == NULL);

    for (int idx = 0; idx < SQUARE_COUNT; ++idx)
    {
        assert(square_to_name(idx, location) == location);
        assert(square_from_name(location) == idx);
    }

    return 0;
}
