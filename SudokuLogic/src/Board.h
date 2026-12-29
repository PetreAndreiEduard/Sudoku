/**
 * @file Board.h
 * @brief The 9x9 grid and the placement rules.
 */
#pragma once

#include "SudokuLogic/BoardConstants.h"

#include <array>
#include <cstddef>

namespace sudoku
{

/** @brief Returns the row of a cell index counted row by row from 0. */
constexpr std::size_t GetCellRow(std::size_t cellIndex)
{
    return cellIndex / kBoardSize;
}

/** @brief Returns the column of a cell index counted row by row from 0. */
constexpr std::size_t GetCellColumn(std::size_t cellIndex)
{
    return cellIndex % kBoardSize;
}

/**
 * @brief A 9x9 grid of values that can be copied and compared.
 *
 * Methods that read or write a cell throw std::out_of_range outside the board.
 */
class Board
{
  public:
    /** @brief Checks whether a value is a digit from 1 to 9. */
    static bool IsValidValue(int value);

    /** @brief Returns the value of a cell, or kEmptyValue. */
    int GetValue(std::size_t row, std::size_t column) const;
    /**
     * @brief Writes a digit into a cell, without checking the Sudoku rules.
     * @throws std::invalid_argument if the value is not from 1 to 9.
     */
    void SetValue(std::size_t row, std::size_t column, int value);
    /** @brief Empties a cell. */
    void ClearValue(std::size_t row, std::size_t column);
    /** @brief Checks whether a cell is empty. */
    bool IsEmpty(std::size_t row, std::size_t column) const;
    /** @brief Checks that no other cell in the row, column or box holds the value. */
    bool CanPlace(std::size_t row, std::size_t column, int value) const;
    /** @brief Checks whether any filled cell breaks the rules. */
    bool HasConflicts() const;
    /** @brief Counts the cells in which this board and the other one both hold the value. */
    std::size_t CountMatching(const Board& other, int value) const;

    /** @brief Compares all cells of two boards. */
    bool operator==(const Board& other) const = default;

  private:
    bool IsOtherCellHolding(std::size_t otherRow, std::size_t otherColumn, std::size_t row, std::size_t column,
                            int value) const;

    std::array<std::array<int, kBoardSize>, kBoardSize> m_cells{};
};

}
