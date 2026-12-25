#pragma once
#include <algorithm>
#include "chess.hpp"
const int SQ = 80, BOARD = 640;
struct Game {
    std::vector<Position> hist{Position()};
    std::vector<std::string> keys{Position().key()}, log;
    std::vector<Move> moves = Position().legal(), choices; 
    int sel = -1;
    bool flip = false, offer = false;
    std::string result;
    Position& pos() { return hist.back(); }
    int reps() { return std::count(keys.begin(), keys.end(), keys.back()); }

    std::string name(int s) { return {char('a' + s % 8), char('8' - s / 8)}; }

    std::string san(const Move& m) {
        Position& p = pos();
        int t = std::abs(p.b[m.from]);
        bool cap = p.b[m.to] || (t == PAWN && m.to == p.ep);
        std::string s;
        if (t == KING && std::abs(m.to - m.from) == 2) s = m.to > m.from ? "O-O" : "O-O-O";
        else {
            if (t != PAWN) {
                s += " PNBRQK"[t];
                bool other = false, file = false, rank = false;
                for (auto& o : moves)
                    if (o.to == m.to && o.from != m.from && p.b[o.from] == p.b[m.from]) {
                        other = true;
                        file |= o.from % 8 == m.from % 8;
                        rank |= o.from / 8 == m.from / 8;
                    }
                if (other && (!file || rank)) s += name(m.from)[0];
                if (file) s += name(m.from)[1];
            } else if (cap) s += name(m.from)[0];
            if (cap) s += 'x';
            s += name(m.to);
            if (m.promo) s += std::string("=") + " PNBRQK"[m.promo];
        }
        Position n = p.after(m);
        if (n.inCheck(n.white)) s += n.legal().empty() ? "#" : "+";
        return s;
    }

    void play(const Move& m) {
        log.push_back(san(m));
        hist.push_back(pos().after(m));
        keys.push_back(pos().key());
        moves = pos().legal();
        sel = -1; offer = false; choices.clear();
        if (moves.empty())
            result = !pos().inCheck(pos().white) ? "Draw: stalemate"
                   : pos().white ? "Checkmate: Black wins" : "Checkmate: White wins";
        else if (pos().insufficient()) result = "Draw: dead position";
        else if (reps() >= 5) result = "Draw: fivefold repetition";
        else if (pos().half >= 150) result = "Draw: 75-move rule";
    }

    void undo() {
        if (hist.size() < 2) return;
        hist.pop_back(); keys.pop_back(); log.pop_back();
        moves = pos().legal();
        sel = -1; offer = false; choices.clear(); result.clear();
    }

    void key(int k) {
        if (k == 'n') { bool f = flip; *this = Game(); flip = f; }
        if (k == 'u') undo();
        if (k == 'f') flip = !flip;
        if (!result.empty()) return;
        if (k == 'r') result = pos().white ? "White resigns: Black wins" : "Black resigns: White wins";
        if (k == 'd' && reps() >= 3) result = "Draw: threefold repetition";
        else if (k == 'd' && pos().half >= 100) result = "Draw: 50-move rule";
        if (k == 'a') { if (offer) result = "Draw by agreement"; offer = true; }
    }

    void click(int x, int y) {
        if (!result.empty() || x >= BOARD) return;
        int c = x / SQ, r = y / SQ;
        if (!choices.empty()) { 
            if (r == 3 && c >= 2 && c < 6) play(choices[c - 2]);
            else choices.clear(), sel = -1;
            return;
        }
        int s = flip ? 63 - (r * 8 + c) : r * 8 + c;
        std::vector<Move> hit;
        for (auto& m : moves)
            if (m.from == sel && m.to == s) hit.push_back(m);
        if (hit.size() == 1) play(hit[0]);
        else if (hit.size() > 1) choices = hit;
        else sel = pos().b[s] * (pos().white ? 1 : -1) > 0 ? s : -1;
    }
};

