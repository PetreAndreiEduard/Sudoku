#include "PuzzleGenerator.h"

#include "Solver.h"

#include <array>

namespace sudoku
{

namespace
{
constexpr std::array<std::size_t, kAllDifficulties.size()> kGivenCellCounts{40, 34, 30, 26};
}

PuzzleGenerator::PuzzleGenerator(unsigned seed) : m_random(seed) {}

Board PuzzleGenerator::Generate(EDifficulty difficulty)
{
    const IRemovalStrategy& removalStrategy = GetRemovalStrategy(difficulty);
    while (true)
    {
        Board board = CreateSolvedBoard();
        if (removalStrategy.RemoveValues(board, GetGivenCellCount(difficulty), m_random))
        {
            return board;
        }
    }
}

std::size_t PuzzleGenerator::GetGivenCellCount(EDifficulty difficulty)
{
    return kGivenCellCounts[static_cast<std::size_t>(difficulty)];
}

Board PuzzleGenerator::CreateSolvedBoard()
{
    Board board;
    Solver(m_random()).FillBoard(board);
    return board;
}

const IRemovalStrategy& PuzzleGenerator::GetRemovalStrategy(EDifficulty difficulty) const
{
    if (difficulty == EDifficulty::Easy || difficulty == EDifficulty::Medium)
    {
        return m_symmetricRemoval;
    }
    return m_randomRemoval;
}

}
