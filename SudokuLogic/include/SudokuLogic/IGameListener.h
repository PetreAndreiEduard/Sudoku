#pragma once

#include "SudokuLogic/EGameState.h"

#include <cstddef>

namespace sudoku
{

/** @brief Observer notified about the events of a game. */
class IGameListener
{
  public:
    virtual ~IGameListener() = default;

    /** @brief Called after a new mistake, with the total number of mistakes. */
    virtual void OnMistakeCountChanged(std::size_t mistakeCount) = 0;
    /** @brief Called once, when the game is won or lost. */
    virtual void OnGameOver(EGameState state) = 0;
};

}
