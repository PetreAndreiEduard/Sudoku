#include "RandomRemovalStrategy.h"

#include "Solver.h"

#include <algorithm>
#include <array>
#include <numeric>

namespace sudoku
{

bool RandomRemovalStrategy::RemoveValues(Board& board, std::size_t givenCellCount, std::mt19937& random) const
{
    std::array<std::size_t, kCellCount> cellIndexes{};
    std::iota(cellIndexes.begin(), cellIndexes.end(), std::size_t{0});
    std::ranges::shuffle(cellIndexes, random);

    Solver solver;
    std::size_t filledCellCount = kCellCount;

    for (std::size_t cellIndex : cellIndexes)
    {
        if (filledCellCount == givenCellCount)
        {
            return true;
        }

        Board candidate = board;
        candidate.ClearValue(GetCellRow(cellIndex), GetCellColumn(cellIndex));
        if (solver.HasOneSolution(candidate))
        {
            board = candidate;
            --filledCellCount;
        }
    }

    return filledCellCount == givenCellCount;
}

}
