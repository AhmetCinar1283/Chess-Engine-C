#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "engine/board.h"

int main(void)
{
    char location[3];
    int test_loc_idx = 63;
    turn_squareLoc_to_str(test_loc_idx, location);

    const char test_loc[] = "a3";
    int loc_idx = turn_squareLoc_to_idx(test_loc);

    const int expected_idx = 16;
    const char expected_location[] = "h8";
    if (loc_idx != expected_idx || strcmp(location, expected_location) != 0)
    {
        fprintf(stderr, "test_square failed\n"
                        "%s: expected %d, got %d\n"
                        "%d: expected %s, got %s\n",
                test_loc, expected_idx, loc_idx,
                test_loc_idx, expected_location, location);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
