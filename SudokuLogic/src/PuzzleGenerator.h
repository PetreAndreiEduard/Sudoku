#pragma once

#include "IPuzzleGenerator.h"
#include "RandomRemovalStrategy.h"
#include "SymmetricRemovalStrategy.h"

#include <cstddef>
#include <random>

namespace sudoku
{

/**
 * @brief Generates puzzles with a single solution.
 *
 * It is the context of the Strategy pattern: the difficulty decides which
 * IRemovalStrategy empties the cells.
 */
class PuzzleGenerator : public IPuzzleGenerator
{
  public:
    /** @brief Creates a generator; equal seeds give equal sequences of puzzles. */
    explicit PuzzleGenerator(unsigned seed);

    Board Generate(EDifficulty difficulty) override;

    /** @brief Returns the number of given cells of a difficulty. */
    static std::size_t GetGivenCellCount(EDifficulty difficulty);

  private:
    Board CreateSolvedBoard();
    const IRemovalStrategy& GetRemovalStrategy(EDifficulty difficulty) const;

    std::mt19937 m_random;
    RandomRemovalStrategy m_randomRemoval;
    SymmetricRemovalStrategy m_symmetricRemoval;
};

}
