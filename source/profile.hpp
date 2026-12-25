#pragma once
#include <algorithm>
#include <cmath>
#include <sstream>
#include <string>
#include <vector>

struct Record { double score; int opp, rating; };
struct Profile {
    std::string name = "Player";
    int rating = 1200, peak = 1200, wins = 0, draws = 0, losses = 0;
    int pending = 0;
    std::vector<Record> games;

    void record(double score, int opp) {
        double expected = 1 / (1 + std::pow(10.0, (opp - rating) / 400.0));
        int k = games.size() < 30 ? 40 : 20;
        rating = std::max(100, rating + (int)std::lround(k * (score - expected)));
        peak = std::max(peak, rating);
        (score == 1 ? wins : score == 0 ? losses : draws)++;
        games.push_back({score, opp, rating});
        pending = 0;
    }
    void rename(const std::string& s) {
        std::string n;
        for (char c : s)
            if ((isalnum((unsigned char)c) || c == ' ') && n.size() < 20) n += c;
        name = n.empty() ? "Player" : n;
    }
    std::string save() const {
        std::ostringstream o;
        o << rating << ' ' << peak << ' ' << wins << ' ' << draws << ' ' << losses << ' ' << pending
          << ' ' << games.size();
        for (auto& g : games) o << ' ' << g.score << ' ' << g.opp << ' ' << g.rating;
        o << '\n' << name;
        return o.str();
    }
    void load(const std::string& s) {
        std::istringstream in(s);
        Profile p;
        size_t n = 0;
        if (!(in >> p.rating >> p.peak >> p.wins >> p.draws >> p.losses >> p.pending >> n) || n > 100000) return;
        p.games.resize(n);
        for (auto& g : p.games) in >> g.score >> g.opp >> g.rating;
        if (!in) return;
        in.ignore();
        std::getline(in, p.name);
        p.rename(p.name);
        *this = p;
    }
    std::string json() const {
        std::string j = "{\"name\":\"" + name + "\",\"rating\":" + std::to_string(rating) +
            ",\"peak\":" + std::to_string(peak) + ",\"w\":" + std::to_string(wins) +
            ",\"d\":" + std::to_string(draws) + ",\"l\":" + std::to_string(losses) + ",\"games\":[";
        for (size_t i = 0; i < games.size(); i++)
            j += (i ? ",[" : "[") + std::to_string(games[i].score) + "," + std::to_string(games[i].opp) +
                 "," + std::to_string(games[i].rating) + "]";
        return j + "]}";
    }
};
