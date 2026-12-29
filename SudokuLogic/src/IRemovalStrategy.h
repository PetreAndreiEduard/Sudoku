#pragma once

#include "Board.h"

#include <cstddef>
#include <random>

namespace sudoku
{

/**
 * @brief Strategy that turns a solved board into a puzzle by emptying cells.
 *
 * Implementations must keep exactly one solution.
 */
class IRemovalStrategy
{
  public:
    virtual ~IRemovalStrategy() = default;

    /**
     * @brief Empties cells until the requested number of values is left.
     * @param board A completely solved board, modified in place.
     * @param givenCellCount Number of cells that stay filled.
     * @param random Source of randomness for the removal order.
     * @return false if the count cannot be reached without losing uniqueness.
     */
    virtual bool RemoveValues(Board& board, std::size_t givenCellCount, std::mt19937& random) const = 0;
};

}
