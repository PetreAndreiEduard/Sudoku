#pragma once

#include "SudokuLogic/EDifficulty.h"
#include "SudokuLogic/EScreen.h"
#include "SudokuLogic/IGame.h"

#include <memory>
#include <optional>

namespace sudoku
{

/** @brief State of the menu: chosen difficulty, current screen and active game. */
class IMenu
{
  public:
    /** @brief Creates a menu with no difficulty selected. */
    static std::unique_ptr<IMenu> Produce();

    virtual ~IMenu() = default;

    /** @brief Chooses the difficulty of the next game. */
    virtual void SelectDifficulty(EDifficulty difficulty) = 0;
    /** @brief Returns the chosen difficulty, if any. */
    virtual std::optional<EDifficulty> GetSelectedDifficulty() const = 0;
    /** @brief Checks whether a game can be started. */
    virtual bool IsPlayUnlocked() const = 0;

    /** @brief Starts a game if play is unlocked and the main menu is shown. */
    virtual void Play() = 0;
    /** @brief Destroys the active game and returns to the main menu. */
    virtual void ReturnToMainMenu() = 0;
    /** @brief Returns the current screen. */
    virtual EScreen GetCurrentScreen() const = 0;

    /** @brief Returns the active game, or nullptr. The menu owns it. */
    virtual IGame* GetGame() const = 0;
};

}
