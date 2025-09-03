#pragma once
#include "Player.h"
#include "Rank.h"
#include <map>
#include <deque>
#include <set>
#include <vector>
#include <algorithm>
#include <iostream>
#include <chrono>
#include <limits>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

enum class QueueStatus {
    SUCCESS,        // player entered in queue
    CANT_ENTER,     // can't enter in queue for some reason
    QUEUE_FULL,     // queue is full
    PLAYER_BLOCKED, // player can't enter in queue
    ALREADY_IN_QUEUE
};

// bucket for each rank
struct Bucket {
    std::deque<Player*> players; // queue ordered by entry time
    size_t maxSize;              // optional per bucket
};

// A match between two players
struct Match {
    int player1Id;
    int player2Id;
    std::chrono::steady_clock::time_point startTime;
    std::chrono::steady_clock::time_point endTime;

    Match(int p1, int p2)
        : player1Id(p1), player2Id(p2), startTime(std::chrono::steady_clock::now()) {}
};

enum class Algorithm {
    BASIC,
    TRUE_SKILL
};

/*
    These functions come into play because TrueSkill not only uses the difference of means (μ1 - μ2), 
    but also takes into account the expected probability of winning, which depends on the overlap of the 
    players' normal distributions.
*/

// PDF
inline double phi(double x) {
    return std::exp(-0.5 * x * x) / std::sqrt(2.0 * M_PI);
}

// CDF
inline double Phi(double x) {
    return 0.5 * (1.0 + std::erf(x / std::sqrt(2.0)));
}

// measure how suprisign was the wictory
inline double V_win(double t) {
    double denom = Phi(t);
    if (denom < 1e-10) denom = 1e-10; // evitar divisão por zero
    return phi(t) / denom;
}

// updates the variance
inline double W_win(double t) {
    double v = V_win(t);
    return v * (v + t);
}

struct Rating {
    double mu;
    double sigma;
    Rating(double m = 25.0, double s = 8.333) : mu(m), sigma(s) {}
};

class TrueSkill {
public:
    TrueSkill(double beta = 4.166, double tau = 0.0833, double drawProb = 0.1)
        : beta(beta), tau(tau), drawProbability(drawProb) {}

    void updateMatch(Rating& winner, Rating& loser) {
        // tau represents the natural evolution of the skill
        winner.sigma = std::sqrt(winner.sigma * winner.sigma + tau * tau);
        loser.sigma = std::sqrt(loser.sigma * loser.sigma + tau * tau);

        double c = std::sqrt(winner.sigma * winner.sigma +
            loser.sigma * loser.sigma +
            2 * beta * beta);

        double t = (winner.mu - loser.mu) / c; // normaliza

        double v = V_win(t);
        double w = W_win(t);

        // update means
        winner.mu += (winner.sigma * winner.sigma / c) * v;
        loser.mu -= (loser.sigma * loser.sigma / c) * v;

        // update variance
        winner.sigma = std::sqrt(std::max(winner.sigma * winner.sigma *
            (1 - (winner.sigma * winner.sigma / (c * c)) * w), 0.01));
        loser.sigma = std::sqrt(std::max(loser.sigma * loser.sigma *
            (1 - (loser.sigma * loser.sigma / (c * c)) * w), 0.01));
    }

private:
    double beta;
    double tau;
    double drawProbability;
};

class Matching {
public:
    Matching(size_t maxSize) : max_queue_size(maxSize), algorithm(Algorithm::BASIC) {
        // init buckets with optional per-bucket limits
        rankBuckets[Rank::BRONZE].maxSize = maxSize;
        rankBuckets[Rank::SILVER].maxSize = maxSize;
        rankBuckets[Rank::GOLD].maxSize = maxSize;
    }

    ~Matching();

    QueueStatus placePlayerInQueue(Player* player);
    Bucket& getPlayersInQueue(Rank rank) { return rankBuckets[rank]; }

    void removePlayerFromQueue(Player* player);

    bool runMatchingAlgorithm(Player* player);
    void setMatchingAlgorithm(Algorithm algo) { algorithm = algo; }

    std::vector<Match*>& getMatches() { return currentMatches; }
    void terminateMatch(Match* match, Player* winner);

private:
    Player* findOpponentBasic(Player* player, Rank rank);
    Player* findOpponentTrueSkill(Player* player);

    size_t max_queue_size; // global queue size limit

    std::map<Rank, Bucket> rankBuckets; // queues per rank
    std::vector<Match*> currentMatches;

    Algorithm algorithm;
};