#include "RandomRemovalStrategy.h"
#include "SymmetricRemovalStrategy.h"
#include "helpers/BoardHelpers.h"

#include <gtest/gtest.h>

#include <random>

namespace sudoku::test
{

class RemovalStrategyTests : public ::testing::Test
{
  protected:
    RemovalStrategyTests()
    {
        Solver(kSeed).FillBoard(m_board);
    }

    bool IsPatternSymmetric() const
    {
        const auto values = GetValues(m_board);
        for (std::size_t cellIndex = 0; cellIndex < kCellCount; ++cellIndex)
        {
            if ((values[cellIndex] == kEmptyValue) != (values[kCellCount - 1 - cellIndex] == kEmptyValue))
            {
                return false;
            }
        }
        return true;
    }

    Board m_board;
    std::mt19937 m_random{kSeed};
};

TEST_F(RemovalStrategyTests, RandomStrategyLeavesTheRequestedCellsWithOneSolution)
{
    ASSERT_TRUE(RandomRemovalStrategy().RemoveValues(m_board, 40, m_random));
    EXPECT_EQ(CountFilledCells(m_board), 40u);
    EXPECT_TRUE(Solver().HasOneSolution(m_board));
}

TEST_F(RemovalStrategyTests, SymmetricStrategyEmptiesTheCenterForAnOddRemovalCount)
{
    ASSERT_TRUE(SymmetricRemovalStrategy().RemoveValues(m_board, 40, m_random));
    EXPECT_EQ(CountFilledCells(m_board), 40u);
    EXPECT_TRUE(m_board.IsEmpty(4, 4));
    EXPECT_TRUE(IsPatternSymmetric());
    EXPECT_TRUE(Solver().HasOneSolution(m_board));
}

TEST_F(RemovalStrategyTests, SymmetricStrategyKeepsTheCenterForAnEvenRemovalCount)
{
    ASSERT_TRUE(SymmetricRemovalStrategy().RemoveValues(m_board, 41, m_random));
    EXPECT_EQ(CountFilledCells(m_board), 41u);
    EXPECT_FALSE(m_board.IsEmpty(4, 4));
    EXPECT_TRUE(IsPatternSymmetric());
}

TEST_F(RemovalStrategyTests, BoardDetectsConflicts)
{
    EXPECT_FALSE(m_board.HasConflicts());
    m_board.SetValue(0, 1, m_board.GetValue(0, 0));
    EXPECT_TRUE(m_board.HasConflicts());
}

TEST_F(RemovalStrategyTests, BoardCountsMatchingValues)
{
    Board other = m_board;
    EXPECT_EQ(m_board.CountMatching(other, 5), kBoardSize);
    EXPECT_EQ(m_board.CountMatching(Board(), 5), 0u);
}

}
