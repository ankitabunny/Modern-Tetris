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
        using KickSet = std::array<Cell, kKickTests>;
        using KickTable = std::array<std::array<KickSet,2>,4>;

        // Lookup: table[fromRotation][direction], direction 0 = clockwise, 1 = counter-clockwise.
        // Test 1 is always {0,0} (plain rotation); the first test whose result does not

        // O never needs kicks.
        constexpr KickSet kKicksO{{{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}};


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


        // Calculates the next rotation state based on clockwise or counterclockwise direction.
        constexpr Rotation nextRotation(Rotation r, RotateDirection d) noexcept {
            // {0,1,2,3} = {Spawn,Right,Reverse,Left}
            const auto v=static_cast<std::uint8_t>(r);

            // Add 1 or subtract 1 
            // Since there are only 4-directions    -1(mod 4)==3(mod 4)
            const auto n= (d==RotateDirection::Clockwise) ? (v+1)%4 : (v+3)%4;

            return static_cast<Rotation>(n);
        }


        // Horizontal centre of the 4x4 box and Spawn row
        // y = -1 places the top of the shape in the hidden row above the board.
        constexpr Cell kSpawnPosition{3,-1};
    }


    // Creates a new piece in its default spawn rotation and spawn position.
    Piece::Piece(PieceType type) noexcept : Piece(type,Rotation::Spawn, kSpawnPosition) {}

    // Returns the four occupied cells in their actual board positions.
    CellArray Piece::cells() const noexcept {
        CellArray out=kShapes[idx(type_)][idx(rotation_)];
        
        // Add the piece's current position to each block's coordinates
        for (Cell &c:out) {
            c.x+=position_.x;
            c.y+=position_.y;
        }
    }

    // Returns a new piece translated by the given offset.
    Piece Piece::moved(int dx, int dy) const noexcept {
        return Piece(type_, rotation_, Cell{position_.x + dx, position_.y + dy});
    }

    // Returns a new piece with the updated rotation while keeping its position unchanged.
    Piece Piece::rotated(RotateDirection dir) const noexcept {
        return Piece(type_, nextRotation(rotation_, dir), position_);
    }

    // Returns the appropriate wall-kick offsets based on the piece type, current rotation, and rotation direction.
    std::span<const Cell,kKickTests> Piece::kickOffsets(RotateDirection dir) const noexcept {
        // O-piece shape donot change on rotation
        if (type_==PieceType::O) return kKicksO;

        const KickTable& table = (type_ ==PieceType::I) ? kKicksI : kKicksJLSTZ; 
        
        // Rotation direction
        // 0-> Clockwise    1-> Anti-Clockwise
        const std::size_t d= (dir==RotateDirection::Clockwise) ? 0 : 1;

        return table[idx(rotation_)][d];
    }
}
