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


