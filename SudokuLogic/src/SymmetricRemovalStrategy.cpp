#include "SymmetricRemovalStrategy.h"

#include "Solver.h"

#include <algorithm>
#include <array>
#include <numeric>

namespace sudoku
{

namespace
{
constexpr std::size_t kCenterCellIndex = kCellCount / 2;
constexpr std::size_t kPairSize = 2;

void ClearCell(Board& board, std::size_t cellIndex)
{
    board.ClearValue(GetCellRow(cellIndex), GetCellColumn(cellIndex));
}
} // namespace

bool SymmetricRemovalStrategy::RemoveValues(Board& board, std::size_t givenCellCount, std::mt19937& random) const
{
    std::size_t filledCellCount = kCellCount;

    if ((kCellCount - givenCellCount) % kPairSize != 0)
    {
        ClearCell(board, kCenterCellIndex);
        --filledCellCount;
    }

    std::array<std::size_t, kCenterCellIndex> cellIndexes{};
    std::iota(cellIndexes.begin(), cellIndexes.end(), std::size_t{0});
    std::ranges::shuffle(cellIndexes, random);

    Solver solver;

    for (std::size_t cellIndex : cellIndexes)
    {
        if (filledCellCount == givenCellCount)
        {
            return true;
        }

        Board candidate = board;
        ClearCell(candidate, cellIndex);
        ClearCell(candidate, kCellCount - 1 - cellIndex);
        if (solver.HasOneSolution(candidate))
        {
            board = candidate;
            filledCellCount -= kPairSize;
        }
    }

    return filledCellCount == givenCellCount;
}

}
