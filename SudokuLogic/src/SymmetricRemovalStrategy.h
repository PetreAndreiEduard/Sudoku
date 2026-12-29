#pragma once

#include "IRemovalStrategy.h"

namespace sudoku
{

/**
 * @brief Empties pairs of cells placed symmetrically about the center.
 *
 * If an odd number of cells has to be removed, the center is emptied first,
 * so the pattern of given cells is always symmetric.
 */
class SymmetricRemovalStrategy : public IRemovalStrategy
{
  public:
    bool RemoveValues(Board& board, std::size_t givenCellCount, std::mt19937& random) const override;
};

}
