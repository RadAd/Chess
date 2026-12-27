#include "Board.h"

#include <tchar.h>

#include <sstream>
#include <stdexcept>

#include "MathUtils.h"

const PieceDef PieceDef::empty = { Colour::None, Piece::None };

Board Board::Create()
{
    Board b;
    for (int x = 0; x < Board::Width; ++x)
    {
        b.SetPiece({ x, 1 }, { Colour::Black, Piece::Pawn });
        b.SetPiece({ x, Board::Height - 2 }, { Colour::White, Piece::Pawn });
    }

    int x = 0;
    for (const Piece p : { Piece::Rook, Piece::Knight, Piece::Bishop, Piece::Queen, Piece::King, Piece::Bishop, Piece::Knight, Piece::Rook })
    {
        b.SetPiece({ x, 0 }, { Colour::Black, p });
        b.SetPiece({ x, Board::Height - 1 }, { Colour::White, p });
        ++x;
    }

    b.m_castling = AllCastling;

    return b;
}

// https://en.wikipedia.org/wiki/Forsyth%E2%80%93Edwards_Notation
Board Board::CreateFromFen(const std::tstring& fen, Colour& active)
{
    Board b;

    std::tstring placement;
    std::tstring colour = _T("w");
    std::tstring castling = _T("-");
    std::tstring enPassant = _T("-");
    // The halfmove clock and fullmove number are not used
    std::basic_istringstream<TCHAR>(fen) >> placement >> colour >> castling >> enPassant;

    Pos p = { 0, 0 };
    for (const TCHAR c : placement)
    {
        PieceDef pd = PieceDef::empty;
        switch (c)
        {
        case _T('p'): pd.c = Colour::Black; pd.p = Piece::Pawn; break;
        case _T('r'): pd.c = Colour::Black; pd.p = Piece::Rook; break;
        case _T('n'): pd.c = Colour::Black; pd.p = Piece::Knight; break;
        case _T('b'): pd.c = Colour::Black; pd.p = Piece::Bishop; break;
        case _T('q'): pd.c = Colour::Black; pd.p = Piece::Queen; break;
        case _T('k'): pd.c = Colour::Black; pd.p = Piece::King; break;
        case _T('P'): pd.c = Colour::White; pd.p = Piece::Pawn; break;
        case _T('R'): pd.c = Colour::White; pd.p = Piece::Rook; break;
        case _T('N'): pd.c = Colour::White; pd.p = Piece::Knight; break;
        case _T('B'): pd.c = Colour::White; pd.p = Piece::Bishop; break;
        case _T('Q'): pd.c = Colour::White; pd.p = Piece::Queen; break;
        case _T('K'): pd.c = Colour::White; pd.p = Piece::King; break;
        case _T('/'):
            if (p.x != Width || p.y >= Height - 1)
                throw std::invalid_argument("FEN: wrong number of squares in a rank or too many ranks");
            p.x = 0;
            ++p.y;
            break;
        case _T('1'): case _T('2'): case _T('3'): case _T('4'): case _T('5'): case _T('6'): case _T('7'): case _T('8'): p.x += (c - _T('0')); break;
        default: throw std::invalid_argument("FEN: unknown piece");
        }

        if (pd != PieceDef::empty)
        {
            if (!Valid(p))
                throw std::invalid_argument("FEN: too many squares in a rank");
            b.SetPiece(p, pd);
            ++p.x;
        }
        if (p.x > Width)
            throw std::invalid_argument("FEN: too many squares in a rank");
    }
    if (p != Pos({ Width, Height - 1 }))
        throw std::invalid_argument("FEN: board is incomplete");

    if (colour != _T("w") && colour != _T("b"))
        throw std::invalid_argument("FEN: unknown active colour");

    if (castling != _T("-"))
    {
        for (const TCHAR c : castling)
        {
            switch (c)
            {
            case _T('K'): b.m_castling |= CastlingRight(Colour::White, true); break;
            case _T('Q'): b.m_castling |= CastlingRight(Colour::White, false); break;
            case _T('k'): b.m_castling |= CastlingRight(Colour::Black, true); break;
            case _T('q'): b.m_castling |= CastlingRight(Colour::Black, false); break;
            default: throw std::invalid_argument("FEN: unknown castling availability");
            }
        }
    }

    if (enPassant != _T("-"))
    {
        if (enPassant.size() != 2 || enPassant[0] < _T('a') || enPassant[0] > _T('h') || (enPassant[1] != _T('3') && enPassant[1] != _T('6')))
            throw std::invalid_argument("FEN: invalid en passant square");
        b.m_enPassant = Pos({ enPassant[0] - _T('a'), Height - (enPassant[1] - _T('0')) });
    }

    active = colour == _T("w") ? Colour::White : Colour::Black;

    return b;
}

PieceDef Board::GetPiece(const Pos p) const
{
    const int idx = ToBoardIndex(p);
    if (idx >= 0)
    {
        for (const Colour c : { Colour::Black, Colour::White })
            for (const Piece p : AllPieces)
            {
                if (pieces(c, p).test(idx))
                    return { c, p };
            }
    }
    return PieceDef::empty;
}

void Board::SetPiece(const Pos p, const PieceDef pd)
{
    const int idx = ToBoardIndex(p);

    {
        const PieceDef pd2 = GetPiece(p);
        if (pd2 != PieceDef::empty)
            pieces(pd2).set(idx, false);
        _ASSERTE(GetPiece(p) == PieceDef::empty);
    }

    if (pd != PieceDef::empty)
        pieces(pd).set(idx, true);
}

std::set<Pos> Board::GetPieces(const PieceDef pd) const
{
    std::set<Pos> ps;

    const auto& bs = pieces(pd);

    for (auto n = bs.to_ullong(), lsb2 = lsb(n); n != 0; n &= ~lsb2, lsb2 = lsb(n))
    {
        const int idx = log2_64(lsb2);
        _ASSERTE(bs.test(idx));
        const Pos p = FromBoardIndex(idx);
        _ASSERTE(idx == ToBoardIndex(p));
        _ASSERTE(GetPiece(p) == pd);

        ps.insert(p);
    }

    return ps;
}
