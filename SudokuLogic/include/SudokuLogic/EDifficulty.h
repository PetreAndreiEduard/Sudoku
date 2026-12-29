/**
 * @file EDifficulty.h
 * @brief Difficulty levels and their names.
 */
#pragma once

#include <array>
#include <string_view>

namespace sudoku
{

/** @brief Difficulty levels, ordered from easiest to hardest. */
enum class EDifficulty
{
    Easy,   ///< 40 given cells, symmetric pattern.
    Medium, ///< 34 given cells, symmetric pattern.
    Hard,   ///< 30 given cells, random pattern.
    Expert  ///< 26 given cells, random pattern.
};

/** @brief All difficulties, in increasing order. */
constexpr std::array kAllDifficulties{EDifficulty::Easy, EDifficulty::Medium, EDifficulty::Hard, EDifficulty::Expert};

/**
 * @brief Returns the display name of a difficulty.
 * @param difficulty The difficulty.
 * @return A name such as "Easy".
 */
std::string_view GetDifficultyName(EDifficulty difficulty);

}
