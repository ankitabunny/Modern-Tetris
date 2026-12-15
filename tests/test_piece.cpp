#include <Piece.h>
#include <gtest/gtest.h>                    // Include Google test Framework

#include <algorithm>
#include <set>
#include <utility>                          // Provide std::pair

using namespace tetris;

namespace {
    // Store all seven piece tyes
    constexpr PieceType kAllTypes[] = {
        PieceType::I , PieceType::O, PieceType::T, PieceType::S,
        PieceType::L , PieceType::Z, PieceType::J
    };

    // Convert four cells of a piece into coordinates
    std::set<std::pair<int,int>> cellSet(const Piece& p) {
        std::set<std::pair<int,int>> s;

        // Insert each cell's X and Y coordinate 
        for (const Cell& c :p.cells()) s.insert({c.x,c.y});
        return s;
    }
}


// Test 1 : Every rotation of piece must contain four different cells
TEST(Piece, FourUniqueCells) {
    for (PieceType t:kAllTypes) {

        // Creates a Piece object of the current type (I, O, T, S, Z, J, or L).
        Piece p{t};

        // Check all four rotation states
        for (int i=0;i<4;i++) {
            // Checks whether two values are equal
            // Adds a debugging statement incase of failure
            EXPECT_EQ(cellSet(p).size(),4u) << "type " << static_cast<int>(t) << " rot " << i;

            p=p.rotated(RotateDirection::Clockwise);
        }
    }
}


// Test 2 : Four clockwise rotation return to original state
TEST(Piece,FourRotations) {
    for (PieceType t:kAllTypes) {
        const Piece start{t};
        Piece p=start;

        for (int i=0;i<4;i++)  p=p.rotated(RotateDirection::Clockwise);

        EXPECT_EQ(p, start) << "type "<<static_cast<int>(t)<<" after 4 clockwise rotations";
    }
}

// Test 3 : One clockwise and one anti clockwise gives same state
TEST(Piece,ReverseRotation) {
    for (PieceType t:kAllTypes) {
        const Piece start{t};
        Piece p=start;

        p.rotated(RotateDirection::Clockwise);
        p.rotated(RotateDirection::CounterClockwise);

        EXPECT_EQ(p, start) << "type "<<static_cast<int>(t)<<" after clockwise-anti clockwise rotation";
    }
}

// Test 4: Every cell spawn in spawn postion
// Horizontally centre and near top of board
TEST(Piece,SpawnPosition) {
    for(PieceType t:kAllTypes) {
        const Piece p{t};

        // Check if incorrect spawn rotation
        EXPECT_EQ(p.rotation(), Rotation::Spawn) << "type "<<static_cast<int>(t)<<" has incorrect Spawn rotation";

        for (const Cell& c : p.cells()) {
            // Ensure x-coordinate is between 3,6
            // Spawn at centre rather than too far right or left
            EXPECT_GE(c.x, 3) << "type " << static_cast<int>(t) << " has cell x=" << c.x;
            EXPECT_LE(c.x, 6) << "type " << static_cast<int>(t) << " has cell x=" << c.x;
            
            // Ensure piece spawn at top of board
            EXPECT_LE(c.y, 1) << "type " << static_cast<int>(t) << " has cell y=" << c.y;
        }
    }
}


// Test 5: I-piece spawn horizontally on row-0
TEST(Piece,ISpawnFlat) {
    const auto cells=cellSet(Piece(PieceType::I));

    // Expected coordinates
    const std::set<std::pair<int,int>> expected {{3,0},{4,0},{5,0},{6,0}};

    EXPECT_EQ(cells,expected) << "I-piece do not spawn horizontally";
}

// Test 6: Moving a piece must translate all cells by same offset
TEST(Piece,MoveCells) {
    const Piece p{PieceType::T};
    int dx=2,dy=3;
    const Piece q=p.moved(dx,dy);

    for (std::size_t i = 0; i < 4; ++i) {
        EXPECT_EQ(q.cells()[i].x, p.cells()[i].x + dx) << "Cell " << i << " has incorrect horizontal movement";
        EXPECT_EQ(q.cells()[i].y, p.cells()[i].y + dy) << "Cell " << i << " has incorrect vertical movement";
    }
}

// Test 7: Rotating O-shape do not change it's shape
// Also it's wall kick offest must be zero
TEST(Piece, OShape) {
    const Piece o{PieceType::O};

    EXPECT_EQ(cellSet(o), cellSet(o.rotated(RotateDirection::Clockwise))) << "O-piece shape changed after clockwise rotation";

    for (const Cell& k : o.kickOffsets(RotateDirection::Clockwise)) {
        EXPECT_EQ(k, (Cell{0, 0}))<< "O-piece has a non-zero wall-kick offset: ("<< k.x << ", " << k.y << ")";
    }
}


// Test 8: The first wall-kick offset must always be (0,0).
TEST(Piece, FirstKickTestIsAlwaysPlainRotation) {
    for (PieceType t : kAllTypes) {
        Piece p{t};

        for (int i = 0; i < 4; ++i) {
            for (RotateDirection d : {RotateDirection::Clockwise, RotateDirection::CounterClockwise}) {
                EXPECT_EQ(p.kickOffsets(d)[0], (Cell{0, 0}))<< "type " << static_cast<int>(t)<< " rotation " << i << " has incorrect first kick offset";
            }

            p = p.rotated(RotateDirection::Clockwise);
        }
    }
}

// Test 9: Verify T-piece wall-kick offsets match SRS rules.
TEST(Piece, TKickOffsetsMatchSrsForSpawnToRight) {
    const auto k = Piece{PieceType::T}.kickOffsets(RotateDirection::Clockwise);

    EXPECT_EQ(k[1], (Cell{-1, 0}))<< "Incorrect kick offset at index 1";

    EXPECT_EQ(k[2], (Cell{-1, -1}))<< "Incorrect kick offset at index 2";

    EXPECT_EQ(k[3], (Cell{0, 2})) << "Incorrect kick offset at index 3";

    EXPECT_EQ(k[4], (Cell{-1, 2})) << "Incorrect kick offset at index 4";
}
