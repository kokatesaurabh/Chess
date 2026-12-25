#pragma once
#include <cstdlib>
#include "chess.hpp"
#include <algorithm>

static int eval(const Position& p) {
    static const int v[] = {0, 100, 320, 330, 500, 900, 0};
    int score = 0;
    for (int s = 0; s < 64; s++) {
        int q = p.b[s], t = std::abs(q);
        if (!q) continue;
        int centre = 14 - std::abs(2 * (s % 8) - 7) - std::abs(2 * (s / 8) - 7);
        int bonus = t == KING ? -centre : t == PAWN ? centre + 5 * (q > 0 ? 6 - s / 8 : s / 8 - 1) : 2 * centre;
        score += (q > 0 ? 1 : -1) * (v[t] + bonus);
    }
    return p.white ? score : -score;
}
static int search(const Position& p, int d, int a, int b) {
    if (p.half >= 100 || p.insufficient()) return 0;
    if (d <= 0) {
        int s = eval(p);
        if (s >= b || d <= -4) return s;
        a = std::max(a, s);
    }
    auto moves = p.legal();
    if (moves.empty()) return p.inCheck(p.white) ? -100000 - d : 0;
    std::stable_sort(moves.begin(), moves.end(), [&](const Move& x, const Move& y) {
        return std::abs(p.b[x.to]) > std::abs(p.b[y.to]); });
    for (auto& m : moves) {
        if (d <= 0 && !p.b[m.to]) continue;
        int s = -search(p.after(m), d - 1, -b, -a);
        if (s >= b) return s;
        a = std::max(a, s);
    }
    return a;
}

