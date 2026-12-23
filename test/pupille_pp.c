#include "global.h"
#include "pokemon.h"
#include "test/test.h"

TEST("Pupille has 2 PP and reaches 5 with PP Max")
{
    EXPECT_EQ(CalculatePPWithBonus(MOVE_PUPILLE, 0, 0), 2);
    EXPECT_EQ(CalculatePPWithBonus(MOVE_PUPILLE, 3, 0), 5);
    EXPECT_EQ(CalculatePPWithBonus(MOVE_PUPILLE, 3 << 2, 1), 5);
}
