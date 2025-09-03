#pragma once
#include <string>
#include <chrono>
#include "Rank.h"

// forward declaration para evitar include circular
struct Match;
struct Rating;

class Player {
public:
    enum class Status { IDLE, IN_QUEUE, IN_MATCH };

    Player(int id, Rank rank, std::string name)
        : id(id),
        rank(rank),
        name(std::move(name)),
        status(Status::IDLE),
        queue_restriction(false),
        currentMatch(nullptr),
        mu(25.0),       // valor inicial padrão do TrueSkill
        sigma(8.333)    // incerteza inicial (~25/3)
    {}

    // --- getters básicos ---
    int getId() const { return id; }
    Rank getRank() const { return rank; }
    const std::string& getName() const { return name; }
    bool getQueueRestriction() const { return queue_restriction; }

    Status getStatus() const { return status; }
    void setStatus(Status s) { status = s; }

    // --- match ---
    void setCurrentMatch(Match* match) { currentMatch = match; }
    Match* getCurrentMatch() const { return currentMatch; }
    void clearCurrentMatch() { currentMatch = nullptr; }

    // --- fila ---
    void setQueueEnterTime() {
        queueEnterTime = std::chrono::steady_clock::now();
    }
    std::chrono::steady_clock::time_point getQueueEnterTime() const {
        return queueEnterTime;
    }
    double getTimeInQueueSeconds() const {
        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<double> diff = now - queueEnterTime;
        return diff.count();
    }

    // --- TrueSkill ---
    double getMu() const { return mu; }
    double getSigma() const { return sigma; }

    void setMu(double value) { mu = value; }
    void setSigma(double value) { sigma = value; }

    double getSkillRating() const {
        // valor conservador usado no TrueSkill: mu - 3*sigma
        return mu - 3 * sigma;
    }

    // atualização direta (simples)
    void updateSkill(double newMu, double newSigma) {
        mu = newMu;
        sigma = newSigma;
    }

    /*
    Rating getRating() const { return Rating(mu, sigma); }

    void setRating(const Rating& r) {
        mu = r.mu;
        sigma = r.sigma;
    }*/


private:
    int id;
    Rank rank;
    bool queue_restriction;
    std::string name;
    Status status;
    Match* currentMatch;
    std::chrono::steady_clock::time_point queueEnterTime;

    // --- TrueSkill params ---
    double mu;    // média da habilidade
    double sigma; // incerteza da habilidade
};
