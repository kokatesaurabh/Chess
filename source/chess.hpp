#pragma once
#include <array>
#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>

enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };
struct Move { int from, to, promo; };

struct Position {
    std::array<int, 64> b{};
    bool white = true;
    int castle = 0, ep = -1, half = 0, full = 1; 

    explicit Position(const std::string& fen =
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1") {
        std::istringstream in(fen);
        std::string board, side, rights, e;
        in >> board >> side >> rights >> e >> half >> full;
        int s = 0;
        for (char c : board) {
            if (c == '/') continue;
            if (isdigit(c)) { s += c - '0'; continue; }
            int p = std::string(" pnbrqk").find((char)tolower(c));
            b[s++] = isupper(c) ? p : -p;
        }
        white = side == "w";
        for (char c : rights) {
            auto i = std::string("KQkq").find(c);
            if (i != std::string::npos) castle |= 1 << i;
        }
        if (e.size() == 2) ep = (8 - (e[1] - '0')) * 8 + e[0] - 'a';
    }

    static bool on(int r, int c) { return r >= 0 && r < 8 && c >= 0 && c < 8; }

    bool attacked(int s, bool byWhite) const {
        int r = s / 8, c = s % 8, me = byWhite ? 1 : -1;
        auto is = [&](int y, int x, int p) { return on(y, x) && b[y * 8 + x] == me * p; };
        int pr = r + (byWhite ? 1 : -1);
        if (is(pr, c - 1, PAWN) || is(pr, c + 1, PAWN)) return true;
        for (int dy = -2; dy <= 2; dy++)
            for (int dx = -2; dx <= 2; dx++) {
                if (std::abs(dx * dy) == 2 && is(r + dy, c + dx, KNIGHT)) return true;
                if (std::abs(dx) < 2 && std::abs(dy) < 2 && (dx || dy)) {
                    if (is(r + dy, c + dx, KING)) return true;
                    for (int y = r + dy, x = c + dx; on(y, x); y += dy, x += dx) {
                        int p = b[y * 8 + x];
                        if (!p) continue;
                        if (p == me * QUEEN || p == me * (dx && dy ? BISHOP : ROOK)) return true;
                        break;
                    }
                }
            }
        return false;
    }

    bool inCheck(bool w) const {
        for (int s = 0; s < 64; s++)
            if (b[s] == (w ? KING : -KING)) return attacked(s, !w);
        return false;
    }

    std::vector<Move> pseudo() const {
        std::vector<Move> m;
        int me = white ? 1 : -1;
        for (int s = 0; s < 64; s++) {
            if (b[s] * me <= 0) continue;
            int t = std::abs(b[s]), r = s / 8, c = s % 8;
            if (t == PAWN) {
                int d = white ? -1 : 1, y = r + d;
                auto add = [&](int to) {
                    if (to / 8 == 0 || to / 8 == 7)
                        for (int p = QUEEN; p >= KNIGHT; p--) m.push_back({s, to, p});
                    else m.push_back({s, to, 0});
                };
                if (on(y, c) && !b[y * 8 + c]) {
                    add(y * 8 + c);
                    if (r == (white ? 6 : 1) && !b[(y + d) * 8 + c]) add((y + d) * 8 + c);
                }
                for (int x : {c - 1, c + 1})
                    if (on(y, x) && (b[y * 8 + x] * me < 0 || y * 8 + x == ep)) add(y * 8 + x);
                continue;
            }
            for (int dy = -2; dy <= 2; dy++)
                for (int dx = -2; dx <= 2; dx++) {
                    if (!dx && !dy) continue;
                    bool jump = std::abs(dx * dy) == 2;
                    bool step = std::abs(dx) < 2 && std::abs(dy) < 2;
                    bool diag = dx && dy;
                    if (t == KNIGHT ? !jump : !step) continue;
                    if ((t == BISHOP && !diag) || (t == ROOK && diag)) continue;
                    for (int y = r + dy, x = c + dx; on(y, x); y += dy, x += dx) {
                        int q = b[y * 8 + x];
                        if (q * me > 0) break;
                        m.push_back({s, y * 8 + x, 0});
                        if (q || t == KNIGHT || t == KING) break;
                    }
                }
            int home = white ? 60 : 4, bit = white ? 1 : 4;
            if (t == KING && s == home && !attacked(s, !white)) {
                if ((castle & bit) && b[s + 3] == me * ROOK && !b[s + 1] && !b[s + 2] &&
                    !attacked(s + 1, !white)) m.push_back({s, s + 2, 0});
                if ((castle & bit * 2) && b[s - 4] == me * ROOK && !b[s - 1] && !b[s - 2] &&
                    !b[s - 3] && !attacked(s - 1, !white)) m.push_back({s, s - 2, 0});
            }
        }
        return m;
    }

    Position after(const Move& m) const {
        Position n = *this;
        int p = b[m.from], t = std::abs(p);
        bool capture = b[m.to] != 0;
        n.b[m.to] = m.promo ? (white ? m.promo : -m.promo) : p;
        n.b[m.from] = 0;
        if (t == PAWN && m.to == ep) { n.b[m.to + (white ? 8 : -8)] = 0; capture = true; }
        if (t == KING && std::abs(m.to - m.from) == 2) {
            int rf = m.to > m.from ? m.from + 3 : m.from - 4;
            n.b[(m.from + m.to) / 2] = n.b[rf];
            n.b[rf] = 0;
        }
        for (int s : {m.from, m.to})
            n.castle &= ~(s == 60 ? 3 : s == 4 ? 12 : s == 63 ? 1 : s == 56 ? 2 :
                          s == 7 ? 4 : s == 0 ? 8 : 0);
        n.ep = (t == PAWN && std::abs(m.to - m.from) == 16) ? (m.from + m.to) / 2 : -1;
        n.half = (t == PAWN || capture) ? 0 : half + 1;
        if (!white) n.full++;
        n.white = !white;
        return n;
    }

    std::vector<Move> legal() const {
        std::vector<Move> out;
        for (auto& m : pseudo())
            if (!after(m).inCheck(white)) out.push_back(m);
        return out;
    }

    std::string key() const {
        std::string k;
        for (int p : b) k += char('g' + p);
        k += white ? 'w' : 'b';
        k += char('A' + castle);
        if (ep >= 0)
            for (auto& m : legal())
                if (m.to == ep && std::abs(b[m.from]) == PAWN) { k += std::to_string(ep); break; }
        return k;
    }

    bool insufficient() const {
        int knights = 0, light = 0, dark = 0;
        for (int s = 0; s < 64; s++) {
            int t = std::abs(b[s]);
            if (t == PAWN || t == ROOK || t == QUEEN) return false;
            if (t == KNIGHT) knights++;
            if (t == BISHOP) ((s / 8 + s % 8) % 2 ? dark : light)++;
        }
        if (knights) return knights == 1 && !light && !dark;
        return !light || !dark;
    }
};

inline long perft(const Position& p, int d) {
    if (!d) return 1;
    long n = 0;
    for (auto& m : p.legal()) n += perft(p.after(m), d - 1);
    return n;
}
