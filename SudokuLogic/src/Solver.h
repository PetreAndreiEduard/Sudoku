#pragma once

#include "Board.h"

#include <array>
#include <cstddef>
#include <optional>
#include <random>

namespace sudoku
{

/** @brief Backtracking solver that always fills the most constrained cell first. */
class Solver
{
  public:
    /** @brief Creates a solver that tries values in increasing order. */
    Solver() = default;
    /** @brief Creates a solver that tries values in a random order given by the seed. */
    explicit Solver(unsigned seed);

    /**
     * @brief Completes a board in place with the first solution found.
     * @return false if the board has conflicts or no solution.
     */
    bool FillBoard(Board& board);
    /** @brief Counts the solutions of a board, stopping at the given limit. */
    std::size_t CountSolutions(Board board, std::size_t limit);
    /** @brief Checks whether a board has exactly one solution. */
    bool HasOneSolution(const Board& board);

  private:
    bool Search(Board& board, std::size_t limit, std::size_t& solutionCount);
    std::optional<std::size_t> FindEmptyCellWithFewestOptions(const Board& board) const;
    std::size_t CountOptions(const Board& board, std::size_t row, std::size_t column) const;
    std::array<int, kBoardSize> GetValuesToTry();

    std::optional<std::mt19937> m_random;
};

}
