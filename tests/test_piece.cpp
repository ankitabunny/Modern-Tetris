#include "Piece.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <set>
#include <utility>

using namespace tetris;

namespace {

constexpr PieceType kAllTypes[] = {PieceType::I, PieceType::O, PieceType::T, PieceType::S,
                                   PieceType::Z, PieceType::J, PieceType::L};

std::set<std::pair<int, int>> cellSet(const Piece& p) {
    std::set<std::pair<int, int>> s;
    for (const Cell& c : p.cells()) s.insert({c.x, c.y});
    return s;
}

}  // namespace

TEST(Piece, EveryRotationOfEveryTypeHasFourDistinctCells) {
    for (PieceType t : kAllTypes) {
        Piece p{t};
        for (int i = 0; i < 4; ++i) {
            EXPECT_EQ(cellSet(p).size(), 4u) << "type " << static_cast<int>(t) << " rot " << i;
            p = p.rotated(RotateDirection::Clockwise);
        }
    }
}

TEST(Piece, FourClockwiseRotationsReturnToStart) {
    for (PieceType t : kAllTypes) {
        const Piece start{t};
        Piece p = start;
        for (int i = 0; i < 4; ++i) p = p.rotated(RotateDirection::Clockwise);
        EXPECT_EQ(p, start);
    }
}

TEST(Piece, ClockwiseThenCounterClockwiseIsIdentity) {
    for (PieceType t : kAllTypes) {
        const Piece start{t};
        EXPECT_EQ(start.rotated(RotateDirection::Clockwise).rotated(RotateDirection::CounterClockwise),
                  start);
    }
}

TEST(Piece, SpawnsInSpawnRotationCentredAtTop) {
    for (PieceType t : kAllTypes) {
        const Piece p{t};
        EXPECT_EQ(p.rotation(), Rotation::Spawn);
        for (const Cell& c : p.cells()) {
            EXPECT_GE(c.x, 3);
            EXPECT_LE(c.x, 6);
            EXPECT_LE(c.y, 1);
        }
    }
}

TEST(Piece, IPieceSpawnsFlatOnRowZero) {
    const auto cells = cellSet(Piece{PieceType::I});
    const std::set<std::pair<int, int>> expected{{3, 0}, {4, 0}, {5, 0}, {6, 0}};
    EXPECT_EQ(cells, expected);
}

TEST(Piece, MovedTranslatesAllCells) {
    const Piece p{PieceType::T};
    const Piece q = p.moved(2, 5);
    for (std::size_t i = 0; i < 4; ++i) {
        EXPECT_EQ(q.cells()[i].x, p.cells()[i].x + 2);
        EXPECT_EQ(q.cells()[i].y, p.cells()[i].y + 5);
    }
}

TEST(Piece, OPieceNeverChangesShapeOrKicks) {
    const Piece o{PieceType::O};
    EXPECT_EQ(cellSet(o), cellSet(o.rotated(RotateDirection::Clockwise)));
    for (const Cell& k : o.kickOffsets(RotateDirection::Clockwise)) {
        EXPECT_EQ(k, (Cell{0, 0}));
    }
}

TEST(Piece, FirstKickTestIsAlwaysPlainRotation) {
    for (PieceType t : kAllTypes) {
        Piece p{t};
        for (int i = 0; i < 4; ++i) {
            for (RotateDirection d : {RotateDirection::Clockwise, RotateDirection::CounterClockwise}) {
                EXPECT_EQ(p.kickOffsets(d)[0], (Cell{0, 0}));
            }
            p = p.rotated(RotateDirection::Clockwise);
        }
    }
}

TEST(Piece, TKickOffsetsMatchSrsForSpawnToRight) {
    // SRS (y-up): (0,0) (-1,0) (-1,+1) (0,-2) (-1,-2); negated y for our y-down grid.
    const auto k = Piece{PieceType::T}.kickOffsets(RotateDirection::Clockwise);
    EXPECT_EQ(k[1], (Cell{-1, 0}));
    EXPECT_EQ(k[2], (Cell{-1, -1}));
    EXPECT_EQ(k[3], (Cell{0, 2}));
    EXPECT_EQ(k[4], (Cell{-1, 2}));
}
