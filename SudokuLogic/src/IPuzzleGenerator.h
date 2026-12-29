#pragma once

#include "Board.h"
#include "SudokuLogic/EDifficulty.h"

namespace sudoku
{

/** @brief Source of puzzles; replaced by a mock in tests. */
class IPuzzleGenerator
{
  public:
    virtual ~IPuzzleGenerator() = default;

    /** @brief Returns a new puzzle of the given difficulty. */
    virtual Board Generate(EDifficulty difficulty) = 0;
};

}
