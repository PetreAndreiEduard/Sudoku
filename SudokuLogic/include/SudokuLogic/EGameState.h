#pragma once

namespace sudoku
{

/** @brief Progress of a game. */
enum class EGameState
{
    InProgress, ///< The player can still enter values.
    Won,        ///< The board matches the solution.
    Lost        ///< The maximum number of mistakes was reached.
};

}
