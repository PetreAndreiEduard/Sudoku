/**
 * @file IGame.h
 * @brief Public interface of a Sudoku game.
 */
#pragma once

#include "SudokuLogic/BoardConstants.h"
#include "SudokuLogic/ECellState.h"
#include "SudokuLogic/EDifficulty.h"
#include "SudokuLogic/EGameState.h"
#include "SudokuLogic/IGameListener.h"

#include <cstddef>
#include <memory>

namespace sudoku
{

constexpr std::size_t kMaxMistakes = 3; ///< Number of mistakes that loses the game.

/**
 * @brief A single game of Sudoku.
 *
 * Rows and columns are counted from 0 to 8. Methods that take a cell
 * throw std::out_of_range if it is outside the board.
 */
class IGame
{
  public:
    /**
     * @brief Creates a game with a newly generated random puzzle.
     * @param difficulty Difficulty of the puzzle.
     * @return The new game.
     */
    static std::unique_ptr<IGame> Produce(EDifficulty difficulty);

    virtual ~IGame() = default;

    /** @brief Subscribes a listener; null and duplicate listeners are ignored. The game does not own it. */
    virtual void AddListener(IGameListener* listener) = 0;
    /** @brief Unsubscribes a listener. */
    virtual void RemoveListener(IGameListener* listener) = 0;

    /** @brief Returns the difficulty of the game. */
    virtual EDifficulty GetDifficulty() const = 0;
    /** @brief Returns the value of a cell, or kEmptyValue. */
    virtual int GetCellValue(std::size_t row, std::size_t column) const = 0;
    /** @brief Checks whether a cell belongs to the initial puzzle. */
    virtual bool IsCellGiven(std::size_t row, std::size_t column) const = 0;
    /** @brief Returns the state of a cell. */
    virtual ECellState GetCellState(std::size_t row, std::size_t column) const = 0;

    /** @brief Selects the cell that receives the next value. */
    virtual void SelectCell(std::size_t row, std::size_t column) = 0;
    /** @brief Checks whether a cell is the selected one. */
    virtual bool IsCellSelected(std::size_t row, std::size_t column) const = 0;
    /**
     * @brief Enters a value in the selected cell.
     *
     * Ignored if no cell is selected, the game is over, the value is invalid,
     * unchanged or completed, or the cell is given or already correct.
     * @param value Digit from 1 to 9.
     */
    virtual void EnterValue(int value) = 0;
    /** @brief Checks whether a digit is placed correctly nine times. */
    virtual bool IsValueCompleted(int value) const = 0;

    /** @brief Returns the number of mistakes made so far. */
    virtual std::size_t GetMistakeCount() const = 0;
    /** @brief Returns the progress of the game. */
    virtual EGameState GetState() const = 0;
};

}
