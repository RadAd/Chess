#pragma once

#include <set>

#include "Board.h"

// The pieces a pawn can become on the last rank
static const Piece PromotionPieces[] = { Piece::Queen, Piece::Rook, Piece::Bishop, Piece::Knight };

std::set<Pos> GetMoves(const Board& b, const Pos p, const bool DoCheckCheck = true);
std::set<Pos> GetThreats(const Board& b, const Pos p);
std::set<Pos> GetCheckThreats(const Board& b, const Colour c);
Board DoMove(const Board& b, const Pos from, const Pos to, bool* fCastle = nullptr, const Piece promotion = Piece::Queen);
bool IsPromotion(const Board& b, const Pos from, const Pos to);

inline bool IsInCheck(const Board& b, const Colour c)
{
    const auto ct = GetCheckThreats(b, c);
    const bool InCheck = !ct.empty();
    return InCheck;
}

bool HasMoves(const Board& b, const Colour c);
bool IsInCheckMate(const Board& b, const Colour c);
bool IsInStalemate(const Board& b, const Colour c);
