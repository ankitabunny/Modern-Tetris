#pragma once

#include <array>                // Provide fixed size arrays
#include <cstdint>              // Provide integer types (int, long long)
#include <span>                 // Provide light-weight view of existing data  

namespace tetris {
    // enum class prevents name collisions and blocks automatic conversion to integers.
    enum class PieceType : std::uint8_t {I, O, T, S, Z, J, L};
    inline constexpr int kPieceTypeCount=7;

    // SRS rotation states: Spawn = 0, Right = R, Reverse = 2, Left = L.
    enum class Rotation : std::uint8_t {Spawn, Right, Reverse, Left};
    enum class RotateDirection : std::uint8_t {Clockwise, CounterClockwise};

    // A board coordinate. x grows right, y grows down. y may be negative
    // (hidden rows above the visible board).
    struct Cell {
        int x{0};       // Horizonatal position
        int y{0};       // Vertical position
        constexpr bool operator==(const Cell&) const = default;
    };

    // Every tetris has exactly 4-block
    using CellArray= std::array<Cell,4>;

    // 5 possible positions when rotating near walls
    inline constexpr std::size_t kKickTests=5;


    class Piece {
        public:
            // Create a piece at spawn position,rotation
            explicit Piece(PieceType type) noexcept;

            // nodiscard -> Warns if return value is ignore
            // noexcept -> Function don't give exception
            [[nodiscard]] PieceType type() const noexcept { return type_; }
            [[nodiscard]] Rotation rotation() const noexcept { return rotation_; }
            [[nodiscard]] Cell position() const noexcept { return position_; }

            // Occupied cells of tetris block
            [[nodiscard]] CellArray cells() const noexcept;

            // Return translated postion (x+dx,y+dx)
            // No collision check here
            [[nodiscard]] Piece moved(int dx,int dy) const noexcept;

            // Return copy rotated in place
            // Without wall and collision check
            [[nodiscard]] Piece rotated(RotateDirection dir) const noexcept;


            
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
}
