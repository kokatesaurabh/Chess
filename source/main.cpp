#include <SDL.h>
#include <SDL_ttf.h>
#include <cstdio>
#include <ctime>
#include <functional>
#include "game.hpp"
#include "ai.hpp"
#include "profile.hpp"

const int W = 1200;
const int RATING[] = {0, 600, 1000, 1300}; // estimated strength of each level
const char* LEVEL[] = {"", "Easy", "Medium", "Hard"};
const SDL_Color WHITE{235, 235, 230, 255}, GREY{160, 165, 170, 255}, GOLD{240, 200, 90, 255};

SDL_Renderer* R;
TTF_Font *big, *font, *small, *huge;
Game g;
Profile me;
std::string file;
int human = 1, level = 2;
bool rated = true, typing = false;
struct Button { SDL_Rect r; std::function<void()> run; };
std::vector<Button> buttons;

void save() { 
    std::string s = me.save();
    if (SDL_RWops* f = SDL_RWFromFile(file.c_str(), "wb")) SDL_RWwrite(f, s.data(), 1, s.size()), SDL_RWclose(f);
}
void settle() { 
    if (!me.pending) {
        if (rated && human && g.result.empty() && g.log.size() >= (human == 1 ? 1u : 2u))
            me.pending = RATING[level], save();
        return;
    }
    if (g.result.empty()) return;
    bool w = g.result.find("White wins") != std::string::npos;
    bool b = g.result.find("Black wins") != std::string::npos;
    me.record(!w && !b ? 0.5 : (w == (human == 1)) ? 1 : 0, me.pending);
    save();
}
void newGame() {
    if (me.pending) me.record(0, me.pending), save(); // abandoned: a loss
    g = Game();
    g.flip = human == -1;
}

void fill(int x, int y, int w, int h, SDL_Color c) {
    SDL_Rect q{x, y, w, h};
    SDL_SetRenderDrawColor(R, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(R, &q);
}
void text(TTF_Font* f, const std::string& s, int x, int y, SDL_Color c, bool centre = false) {
    SDL_Surface* sf = TTF_RenderUTF8_Blended(f, s.c_str(), c);
    if (!sf) return;
    SDL_Texture* t = SDL_CreateTextureFromSurface(R, sf);
    SDL_Rect q{centre ? x - sf->w / 2 : x, centre ? y - sf->h / 2 : y, sf->w, sf->h};
    SDL_RenderCopy(R, t, nullptr, &q);
    SDL_DestroyTexture(t);
    SDL_FreeSurface(sf);
}
void piece(int p, int x, int y) {
    static const char* gl[] = {"", "♟", "♞", "♝", "♜", "♛", "♚"};
    SDL_Color ink{25, 25, 30, 255}, ivory{252, 250, 240, 255};
    for (int dx = -2; dx <= 2; dx += 2)
        for (int dy = -2; dy <= 2; dy += 2)
            text(big, gl[std::abs(p)], x + dx, y + dy, p > 0 ? ink : ivory, true);
    text(big, gl[std::abs(p)], x, y, p > 0 ? ivory : ink, true);
}
void button(int x, int y, int w, const std::string& label, std::function<void()> run) {
    fill(x, y, w, 30, {62, 74, 84, 255});
    text(small, label, x + w / 2, y + 15, WHITE, true);
    buttons.push_back({{x, y, w, 30}, run});
}

void draw() {
    Position& p = g.pos();
    buttons.clear();
    fill(0, 0, W, BOARD, {34, 40, 46, 255});
    bool check = p.inCheck(p.white);
    for (int i = 0; i < 64; i++) {
        int s = g.flip ? 63 - i : i, x = i % 8 * SQ, y = i / 8 * SQ;
        bool dark = (i / 8 + i % 8) % 2;
        SDL_Color a{222, 228, 210, 255}, b{92, 130, 120, 255};
        fill(x, y, SQ, SQ, dark ? b : a);
        if (s == g.sel) fill(x, y, SQ, SQ, {240, 200, 60, 150});
        if (check && p.b[s] == (p.white ? KING : -KING)) fill(x, y, SQ, SQ, {210, 60, 50, 190});
        if (i % 8 == 0) text(small, g.name(s).substr(1), x + 3, y + 1, dark ? a : b);
        if (i / 8 == 7) text(small, g.name(s).substr(0, 1), x + 68, y + 60, dark ? a : b);
        if (p.b[s]) piece(p.b[s], x + SQ / 2, y + SQ / 2);
        for (auto& m : g.moves)
            if (m.from == g.sel && m.to == s) {
                fill(x + 32, y + (p.b[s] ? 68 : 32), 16, p.b[s] ? 8 : 16, {200, 70, 50, 220});
                break;
            }
    }

    text(font, !g.result.empty() ? g.result
         : std::string(p.white ? "White" : "Black") + " to move" + (check ? " (check)" : ""), 656, 16, GOLD);
    int start = std::max(0, ((int)g.log.size() + 1) / 2 - 12);
    for (int i = start * 2; i < (int)g.log.size(); i++) {
        int y = 52 + (i / 2 - start) * 24;
        if (i % 2 == 0) text(font, std::to_string(i / 2 + 1) + ".", 656, y, GREY);
        text(font, g.log[i], 704 + (i % 2) * 90, y, WHITE);
    }
    bool live = me.pending > 0;
    button(656, 360, 250, human == 1 ? "You play White" : human == -1 ? "You play Black" : "Two players",
           [live] { if (!live) { human = human == 1 ? -1 : human == -1 ? 0 : 1; newGame(); } });
    button(656, 396, 122, LEVEL[level] + std::string(" ") + std::to_string(RATING[level]),
           [live] { if (!live) level = level % 3 + 1; });
    button(784, 396, 122, rated ? "Rated" : "Practice", [live] { if (!live) rated = !rated; });
    button(656, 440, 122, "New game", newGame);
    button(784, 440, 122, "Flip board", [] { g.flip = !g.flip; });
    button(656, 476, 122, "Resign", [] { g.key('r'); });
    if (!human || !rated)
        button(784, 476, 122, "Undo", [] { g.undo(); if (human && g.pos().white != (human == 1)) g.undo(); });
    if (g.result.empty() && (g.reps() >= 3 || p.half >= 100))
        button(656, 512, 250, "Claim draw", [] { g.key('d'); });
    if (!human && g.result.empty())
        button(656, 548, 250, g.offer ? "Accept draw" : "Offer draw", [] { g.key('a'); });

    fill(930, 0, 270, BOARD, {44, 52, 60, 255});
    text(font, me.name + (typing ? "|" : ""), 950, 16, typing ? GOLD : WHITE);
    buttons.push_back({{950, 12, 230, 30}, [] { typing = true; me.name.clear(); }});
    text(small, "Click the name to change it", 950, 44, GREY);
    text(huge, std::to_string(me.rating), 950, 66, WHITE);
    text(small, "Peak " + std::to_string(me.peak), 950, 130, GREY);
    text(small, "Won " + std::to_string(me.wins) + "   Drawn " + std::to_string(me.draws) +
         "   Lost " + std::to_string(me.losses), 950, 152, GREY);
    int n = me.games.size(), first = std::max(0, n - 40), lo = me.rating, hi = me.rating;
    std::vector<int> r{first ? me.games[first - 1].rating : 1200};
    for (int i = first; i < n; i++) r.push_back(me.games[i].rating);
    for (int v : r) lo = std::min(lo, v), hi = std::max(hi, v);
    SDL_SetRenderDrawColor(R, 90, 200, 170, 255);
    for (size_t i = 1; i < r.size(); i++) {
        auto x = [&](size_t k) { return 950 + int(230 * k / (r.size() - 1)); };
        auto y = [&](int v) { return 270 - 80 * (v - lo + 10) / (hi - lo + 20); };
        SDL_RenderDrawLine(R, x(i - 1), y(r[i - 1]), x(i), y(r[i]));
    }
    text(font, "Recent games", 950, 290, WHITE);
    for (int i = n - 1, y = 320; i >= 0 && i >= n - 12; i--, y += 24) {
        auto& m = me.games[i];
        int d = m.rating - (i ? me.games[i - 1].rating : 1200);
        text(small, std::string(m.score == 1 ? "Win" : m.score == 0 ? "Loss" : "Draw") + " vs " +
             std::to_string(m.opp) + "   " + (d > 0 ? "+" : "") + std::to_string(d), 950, y, GREY);
    }
    if (!g.choices.empty()) {
        fill(0, 0, BOARD, BOARD, {0, 0, 0, 140});
        for (int i = 0; i < 4; i++) {
            fill(160 + i * SQ + 2, 242, SQ - 4, SQ - 4, {210, 190, 140, 255});
            piece((p.white ? 1 : -1) * g.choices[i].promo, 200 + i * SQ, 280);
        }
    }
    SDL_RenderPresent(R);
}

void computer() {
    if (!human || !g.result.empty() || g.pos().white == (human == 1)) return;
    draw();
    SDL_Delay(250);
    int best = -1000000;
    Move pick = g.moves[0];
    for (auto& m : g.moves) {
        Position n = g.pos().after(m);
        int s = -search(n, level - 1, -1000000, 1000000) + std::rand() % 8;
        if (std::count(g.keys.begin(), g.keys.end(), n.key()) && eval(g.pos()) > 100) s -= 80;
        if (s > best) best = s, pick = m;
    }
    g.play(pick);
    settle();
    SDL_FlushEvent(SDL_MOUSEBUTTONDOWN); 
}

int main(int, char**) {
    if (SDL_Init(SDL_INIT_VIDEO) || TTF_Init()) { puts(SDL_GetError()); return 1; }
    std::srand((unsigned)std::time(nullptr));
    SDL_Window* win = SDL_CreateWindow("Chess", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, W, BOARD,
                                       SDL_WINDOW_RESIZABLE);
    R = SDL_CreateRenderer(win, -1, 0);
    SDL_RenderSetLogicalSize(R, W, BOARD); 
    SDL_SetRenderDrawBlendMode(R, SDL_BLENDMODE_BLEND);
    char* base = SDL_GetBasePath();
    std::string local = std::string(base ? base : "") + "DejaVuSans.ttf";
    const char* paths[] = {local.c_str(), "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"};
    for (const char* f : paths)
        if ((big = TTF_OpenFont(f, 62))) {
            font = TTF_OpenFont(f, 18); small = TTF_OpenFont(f, 14); huge = TTF_OpenFont(f, 48);
            break;
        }
    if (!big) { puts("DejaVuSans.ttf not found."); return 1; }
    char* dir = SDL_GetPrefPath("ClaudeChess", "Chess");
    file = std::string(dir ? dir : "") + "profile.txt";
    if (char* data = (char*)SDL_LoadFile(file.c_str(), nullptr)) me.load(data), SDL_free(data);
    if (me.pending) me.record(0, me.pending), save();
    SDL_Event e;
    draw();
    while (SDL_WaitEvent(&e) && e.type != SDL_QUIT) {
        if (typing && e.type == SDL_TEXTINPUT && me.name.size() < 20) me.name += e.text.text;
        if (typing && e.type == SDL_KEYDOWN) {
            if (e.key.keysym.sym == SDLK_BACKSPACE && !me.name.empty()) me.name.pop_back();
            if (e.key.keysym.sym == SDLK_RETURN) typing = false, me.rename(me.name), save();
        }
        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
            if (typing) typing = false, me.rename(me.name), save();
            SDL_Point pt{e.button.x, e.button.y};
            if (pt.x < BOARD) g.click(pt.x, pt.y);
            else for (auto b : buttons)
                if (SDL_PointInRect(&pt, &b.r)) { b.run(); break; }
            settle();
            computer();
        }
        draw();
    }
    SDL_Quit();
    return 0;
}
