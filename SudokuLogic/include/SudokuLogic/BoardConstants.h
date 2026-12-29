/**
 * @file BoardConstants.h
 * @brief Dimensions of the board and limits of the cell values.
 */
#pragma once

#include <cstddef>

/** @brief Game logic of the Sudoku application, independent of the user interface. */
namespace sudoku
{

constexpr std::size_t kBoardSize = 9;                       ///< Rows and columns of the board.
constexpr std::size_t kBoxSize = 3;                         ///< Rows and columns of a box.
constexpr std::size_t kCellCount = kBoardSize * kBoardSize; ///< Number of cells on the board.

constexpr int kEmptyValue = 0; ///< Value of an empty cell.
constexpr int kMinValue = 1;   ///< Smallest digit that can be placed.
constexpr int kMaxValue = 9;   ///< Largest digit that can be placed.

}
