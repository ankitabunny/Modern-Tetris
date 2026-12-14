#pragma once

#include <array>
#include <cstdint>
#include <span>

namespace tetris {

enum class PieceType : std::uint8_t { I, O, T, S, Z, J, L };
inline constexpr int kPieceTypeCount = 7;

/// SRS rotation states: Spawn = 0, Right = R, Reverse = 2, Left = L.
enum class Rotation : std::uint8_t { Spawn, Right, Reverse, Left };

enum class RotateDirection : std::uint8_t { Clockwise, CounterClockwise };

/// A board coordinate. x grows right, y grows down. y may be negative
/// (hidden rows above the visible board).
struct Cell {
    int x{0};
    int y{0};
    constexpr bool operator==(const Cell&) const = default;
};

using CellArray = std::array<Cell, 4>;

/// Number of wall-kick offsets tried per rotation (offset 0 is always {0,0}).
inline constexpr std::size_t kKickTests = 5;

/// Immutable value type describing a tetromino's type, rotation and position.
///
/// The position is the top-left corner of the piece's bounding box
/// (4x4 for I, 3x3 for the rest, though O is stored in 4x4 for uniformity).
/// All state-changing operations return a new Piece, so callers can build
/// a candidate, test it for collision, and only then commit it.
class Piece {
public:
    /// Creates a piece in its spawn rotation at the spawn position
    /// (horizontally centred, in the hidden rows above the board).
    explicit Piece(PieceType type) noexcept;

    [[nodiscard]] PieceType type() const noexcept { return type_; }
    [[nodiscard]] Rotation rotation() const noexcept { return rotation_; }
    [[nodiscard]] Cell position() const noexcept { return position_; }

    /// The four occupied cells in board coordinates.
    [[nodiscard]] CellArray cells() const noexcept;

    /// Returns a copy translated by (dx, dy). No collision checking.
    [[nodiscard]] Piece moved(int dx, int dy) const noexcept;

    /// Returns a copy rotated in place, without any wall kick. No collision checking.
    [[nodiscard]] Piece rotated(RotateDirection dir) const noexcept;

    /// SRS wall-kick offsets to try, in order, when rotating in `dir` from
    /// the current rotation. Offsets are already converted to our y-down
    /// coordinates. The O piece returns {0,0} for every test.
    [[nodiscard]] std::span<const Cell, kKickTests>
    kickOffsets(RotateDirection dir) const noexcept;

    constexpr bool operator==(const Piece&) const = default;

private:
    Piece(PieceType type, Rotation rotation, Cell position) noexcept
        : type_{type}, rotation_{rotation}, position_{position} {}

    PieceType type_;
    Rotation rotation_;
    Cell position_;
};

}  // namespace tetris
