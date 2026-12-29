#pragma once

#include "IRemovalStrategy.h"

namespace sudoku
{

/** @brief Empties one cell at a time, in random order. */
class RandomRemovalStrategy : public IRemovalStrategy
{
  public:
    bool RemoveValues(Board& board, std::size_t givenCellCount, std::mt19937& random) const override;
};

}
