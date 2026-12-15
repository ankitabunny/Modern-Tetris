#include <Piece.h>
#include <cstddef>                          // header for basic memory sizes, pointer math, and raw bytes.

namespace tetris {
    namespace {
        // Converts PieceType into a size_t index for array access.
        constexpr std::size_t idx(PieceType t) noexcept { return static_cast<std::size_t>(t); }
        constexpr std::size_t idx(Rotation r) noexcept { return static_cast<std::size_t>(r); }



        // --- Shapes -----------------------------------------------------------------
        // Each piece is stored as 4 cells inside a 4x4 box, one set per rotation state
        // (Spawn, Right, Reverse, Left), following the Super Rotation System (SRS).
        // Coordinates are (x, y) with y growing downward.
        using Shape =std::array<CellArray,4>;

        // Stores the shape coordinates of all 7 Tetris pieces in all 4 rotation states.
        constexpr std::array<Shape, kPieceTypeCount> kShapes{{

            // I-piece: 4 blocks in horizontal and vertical orientations.
            Shape{{{{{0, 1}, {1, 1}, {2, 1}, {3, 1}}},          // Spawn: Horizontal
                {{{2, 0}, {2, 1}, {2, 2}, {2, 3}}},             // Right: Vertical
                {{{0, 2}, {1, 2}, {2, 2}, {3, 2}}},             // Reverse: Horizontal
                {{{1, 0}, {1, 1}, {1, 2}, {1, 3}}}}},           // Left: Vertical

            // O-piece: Same 2x2 shape in all four rotations.
            Shape{{{{{1, 0}, {2, 0}, {1, 1}, {2, 1}}},          // Spawn
                {{{1, 0}, {2, 0}, {1, 1}, {2, 1}}},             // Right
                {{{1, 0}, {2, 0}, {1, 1}, {2, 1}}},             // Reverse
                {{{1, 0}, {2, 0}, {1, 1}, {2, 1}}}}},           // Left

            // T-piece: Three blocks with one block forming the stem.
            Shape{{{{{1, 0}, {0, 1}, {1, 1}, {2, 1}}},          // Spawn
                {{{1, 0}, {1, 1}, {2, 1}, {1, 2}}},             // Right
                {{{0, 1}, {1, 1}, {2, 1}, {1, 2}}},             // Reverse
                {{{1, 0}, {0, 1}, {1, 1}, {1, 2}}}}},           // Left

            // S-piece: Two blocks on top-right and two on bottom-left.
            Shape{{{{{1, 0}, {2, 0}, {0, 1}, {1, 1}}},          // Spawn
                {{{1, 0}, {1, 1}, {2, 1}, {2, 2}}},             // Right
                {{{1, 1}, {2, 1}, {0, 2}, {1, 2}}},             // Reverse
                {{{0, 0}, {0, 1}, {1, 1}, {1, 2}}}}},           // Left

            // Z-piece: Two blocks on top-left and two on bottom-right.
            Shape{{{{{0, 0}, {1, 0}, {1, 1}, {2, 1}}},          // Spawn
                {{{2, 0}, {1, 1}, {2, 1}, {1, 2}}},             // Right
                {{{0, 1}, {1, 1}, {1, 2}, {2, 2}}},             // Reverse
                {{{1, 0}, {0, 1}, {1, 1}, {0, 2}}}}},           // Left

            // J-piece: Three blocks along the bottom with one on the upper-left.
            Shape{{{{{0, 0}, {0, 1}, {1, 1}, {2, 1}}},          // Spawn
                {{{1, 0}, {2, 0}, {1, 1}, {1, 2}}},             // Right
                {{{0, 1}, {1, 1}, {2, 1}, {2, 2}}},             // Reverse
                {{{1, 0}, {1, 1}, {0, 2}, {1, 2}}}}},           // Left

            // L-piece: Three blocks along the bottom with one on the upper-right.
            Shape{{{{{2, 0}, {0, 1}, {1, 1}, {2, 1}}},          // Spawn
                {{{1, 0}, {1, 1}, {1, 2}, {2, 2}}},             // Right
                {{{0, 1}, {1, 1}, {2, 1}, {0, 2}}},             // Reverse
                {{{0, 0}, {1, 0}, {1, 1}, {1, 2}}}}},           // Left

        }};

        // --- Wall kicks -------------------------------------------------------------
        
        // O never needs kicks.
        constexpr KickSet kKicksO{{{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}};
    }
}
