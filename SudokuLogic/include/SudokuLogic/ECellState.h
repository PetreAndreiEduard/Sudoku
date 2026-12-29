#pragma once

namespace sudoku
{

/** @brief State of a board cell, as shown to the player. */
enum class ECellState
{
    Empty,   ///< Nothing was entered yet.
    Given,   ///< Part of the initial puzzle; cannot be changed.
    Correct, ///< Entered by the player and matching the solution.
    Wrong    ///< Entered by the player and not matching the solution.
};

}
