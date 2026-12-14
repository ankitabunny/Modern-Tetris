#include "Piece.h"

#include <cstddef>

namespace tetris {
namespace {

constexpr std::size_t idx(PieceType t) noexcept { return static_cast<std::size_t>(t); }
constexpr std::size_t idx(Rotation r) noexcept { return static_cast<std::size_t>(r); }

// --- Shapes -----------------------------------------------------------------
// Each piece is stored as 4 cells inside a 4x4 box, one set per rotation state
// (Spawn, Right, Reverse, Left), following the Super Rotation System (SRS).
// Coordinates are (x, y) with y growing downward.
using Shape = std::array<CellArray, 4>;

constexpr std::array<Shape, kPieceTypeCount> kShapes{{
    // I
    Shape{{{{{0, 1}, {1, 1}, {2, 1}, {3, 1}}},
           {{{2, 0}, {2, 1}, {2, 2}, {2, 3}}},
           {{{0, 2}, {1, 2}, {2, 2}, {3, 2}}},
           {{{1, 0}, {1, 1}, {1, 2}, {1, 3}}}}},
    // O (identical in every rotation)
    Shape{{{{{1, 0}, {2, 0}, {1, 1}, {2, 1}}},
           {{{1, 0}, {2, 0}, {1, 1}, {2, 1}}},
           {{{1, 0}, {2, 0}, {1, 1}, {2, 1}}},
           {{{1, 0}, {2, 0}, {1, 1}, {2, 1}}}}},
    // T
    Shape{{{{{1, 0}, {0, 1}, {1, 1}, {2, 1}}},
           {{{1, 0}, {1, 1}, {2, 1}, {1, 2}}},
           {{{0, 1}, {1, 1}, {2, 1}, {1, 2}}},
           {{{1, 0}, {0, 1}, {1, 1}, {1, 2}}}}},
    // S
    Shape{{{{{1, 0}, {2, 0}, {0, 1}, {1, 1}}},
           {{{1, 0}, {1, 1}, {2, 1}, {2, 2}}},
           {{{1, 1}, {2, 1}, {0, 2}, {1, 2}}},
           {{{0, 0}, {0, 1}, {1, 1}, {1, 2}}}}},
    // Z
    Shape{{{{{0, 0}, {1, 0}, {1, 1}, {2, 1}}},
           {{{2, 0}, {1, 1}, {2, 1}, {1, 2}}},
           {{{0, 1}, {1, 1}, {1, 2}, {2, 2}}},
           {{{1, 0}, {0, 1}, {1, 1}, {0, 2}}}}},
    // J
    Shape{{{{{0, 0}, {0, 1}, {1, 1}, {2, 1}}},
           {{{1, 0}, {2, 0}, {1, 1}, {1, 2}}},
           {{{0, 1}, {1, 1}, {2, 1}, {2, 2}}},
           {{{1, 0}, {1, 1}, {0, 2}, {1, 2}}}}},
    // L
    Shape{{{{{2, 0}, {0, 1}, {1, 1}, {2, 1}}},
           {{{1, 0}, {1, 1}, {1, 2}, {2, 2}}},
           {{{0, 1}, {1, 1}, {2, 1}, {0, 2}}},
           {{{0, 0}, {1, 0}, {1, 1}, {1, 2}}}}},
}};

// --- Wall kicks -------------------------------------------------------------
// SRS publishes kick data in a y-UP system. The tables below are already
// converted to our y-DOWN system (y negated), so no runtime conversion is needed.
//
// Lookup: table[fromRotation][direction], direction 0 = clockwise, 1 = counter-clockwise.
// Test 1 is always {0,0} (plain rotation); the first test whose result does not
// collide wins. See Collision::tryRotate.
using KickSet = std::array<Cell, kKickTests>;
using KickTable = std::array<std::array<KickSet, 2>, 4>;

// J, L, S, T, Z
constexpr KickTable kKicksJLSTZ{{
    // from Spawn: ->Right (CW), ->Left (CCW)
    {{{{{0, 0}, {-1, 0}, {-1, -1}, {0, 2}, {-1, 2}}},
      {{{0, 0}, {1, 0}, {1, -1}, {0, 2}, {1, 2}}}}},
    // from Right: ->Reverse (CW), ->Spawn (CCW)
    {{{{{0, 0}, {1, 0}, {1, 1}, {0, -2}, {1, -2}}},
      {{{0, 0}, {1, 0}, {1, 1}, {0, -2}, {1, -2}}}}},
    // from Reverse: ->Left (CW), ->Right (CCW)
    {{{{{0, 0}, {1, 0}, {1, -1}, {0, 2}, {1, 2}}},
      {{{0, 0}, {-1, 0}, {-1, -1}, {0, 2}, {-1, 2}}}}},
    // from Left: ->Spawn (CW), ->Reverse (CCW)
    {{{{{0, 0}, {-1, 0}, {-1, 1}, {0, -2}, {-1, -2}}},
      {{{0, 0}, {-1, 0}, {-1, 1}, {0, -2}, {-1, -2}}}}},
}};

// I has its own table because its rotation centre lies between cells.
constexpr KickTable kKicksI{{
    {{{{{0, 0}, {-2, 0}, {1, 0}, {-2, 1}, {1, -2}}},
      {{{0, 0}, {-1, 0}, {2, 0}, {-1, -2}, {2, 1}}}}},
    {{{{{0, 0}, {-1, 0}, {2, 0}, {-1, -2}, {2, 1}}},
      {{{0, 0}, {2, 0}, {-1, 0}, {2, -1}, {-1, 2}}}}},
    {{{{{0, 0}, {2, 0}, {-1, 0}, {2, -1}, {-1, 2}}},
      {{{0, 0}, {1, 0}, {-2, 0}, {1, 2}, {-2, -1}}}}},
    {{{{{0, 0}, {1, 0}, {-2, 0}, {1, 2}, {-2, -1}}},
      {{{0, 0}, {-2, 0}, {1, 0}, {-2, 1}, {1, -2}}}}},
}};

// O never needs kicks.
constexpr KickSet kKicksO{{{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}};

constexpr Rotation nextRotation(Rotation r, RotateDirection d) noexcept {
    const auto v = static_cast<std::uint8_t>(r);
    const auto n = (d == RotateDirection::Clockwise) ? (v + 1) % 4 : (v + 3) % 4;
    return static_cast<Rotation>(n);
}

// Horizontal centre of the 4x4 box on a 10-wide board, and the spawn row.
// y = -1 places the top of the shape in the hidden row above the board.
constexpr Cell kSpawnPosition{3, -1};

}  // namespace

Piece::Piece(PieceType type) noexcept : Piece(type, Rotation::Spawn, kSpawnPosition) {}

CellArray Piece::cells() const noexcept {
    CellArray out = kShapes[idx(type_)][idx(rotation_)];
    for (Cell& c : out) {
        c.x += position_.x;
        c.y += position_.y;
    }
    return out;
}

Piece Piece::moved(int dx, int dy) const noexcept {
    return Piece(type_, rotation_, Cell{position_.x + dx, position_.y + dy});
}

Piece Piece::rotated(RotateDirection dir) const noexcept {
    return Piece(type_, nextRotation(rotation_, dir), position_);
}

std::span<const Cell, kKickTests> Piece::kickOffsets(RotateDirection dir) const noexcept {
    if (type_ == PieceType::O) {
        return kKicksO;
    }
    const KickTable& table = (type_ == PieceType::I) ? kKicksI : kKicksJLSTZ;
    const std::size_t d = (dir == RotateDirection::Clockwise) ? 0 : 1;
    return table[idx(rotation_)][d];
}

}  // namespace tetris
