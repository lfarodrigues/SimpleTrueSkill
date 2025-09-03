#include "Matching.h"
#include "ObjectAccessor.h"
#include <iostream>

Matching::~Matching() {
    // liberar memória de todos os matches
    for (auto* match : currentMatches) {
        delete match;
    }
    currentMatches.clear();
}

QueueStatus Matching::placePlayerInQueue(Player* player) {
    int id = player->getId();

    if (player->getStatus() != Player::Status::IDLE)
        return QueueStatus::CANT_ENTER;

    if (player->getQueueRestriction())
        return QueueStatus::PLAYER_BLOCKED;

    if (player->getStatus() == Player::Status::IN_QUEUE)
        return QueueStatus::ALREADY_IN_QUEUE;

    Bucket& bucket = rankBuckets[player->getRank()];
    if (bucket.players.size() >= bucket.maxSize)
        return QueueStatus::QUEUE_FULL;

    player->setQueueEnterTime();
    player->setStatus(Player::Status::IN_QUEUE); // ← novo

    bucket.players.push_back(player);

    return QueueStatus::SUCCESS;
}

bool Matching::runMatchingAlgorithm(Player* player) {
    Player* opponent = nullptr;

    if (algorithm == Algorithm::BASIC) {
        opponent = findOpponentBasic(player, player->getRank());
    }
    else if (algorithm == Algorithm::TRUE_SKILL) {
        opponent = findOpponentTrueSkill(player);
    }

    if (!opponent) return false;

    int id1 = player->getId();
    int id2 = opponent->getId();

    Match* newMatch = new Match{ id1, id2 };
    currentMatches.push_back(newMatch);

    player->setCurrentMatch(newMatch);
    opponent->setCurrentMatch(newMatch);

    player->setStatus(Player::Status::IN_MATCH);
    opponent->setStatus(Player::Status::IN_MATCH);

    // remover da fila
    auto eraseFromBucket = [](Bucket& b, Player* p) {
        auto it = std::find(b.players.begin(), b.players.end(), p);
        if (it != b.players.end()) b.players.erase(it);
        };
    eraseFromBucket(rankBuckets[player->getRank()], player);
    eraseFromBucket(rankBuckets[opponent->getRank()], opponent);

    std::cout << "Match created ("
        << (algorithm == Algorithm::BASIC ? "Rank" : "TrueSkill")
        << "): " << id1 << " vs " << id2 << "\n";

    return true;
}

Player* Matching::findOpponentBasic(Player* player, Rank rank) {
    auto& bucket = rankBuckets[rank].players;
    for (auto* p : bucket)
        if (p->getId() != player->getId() && !p->getCurrentMatch())
            return p;
    return nullptr;
}

Player* Matching::findOpponentTrueSkill(Player* player) {
    double bestDiff = std::numeric_limits<double>::max();
    Player* bestOpponent = nullptr;

    for (auto it = rankBuckets.begin(); it != rankBuckets.end(); ++it) {
        Bucket& bucket = it->second; // acessa o bucket

        for (std::deque<Player*>::iterator pit = bucket.players.begin();
            pit != bucket.players.end(); ++pit) {
            Player* p = *pit;

            if (p->getId() == player->getId() || p->getCurrentMatch())
                continue;

            double diff = std::abs(player->getSkillRating() - p->getSkillRating());
            if (diff < bestDiff) {
                bestDiff = diff;
                bestOpponent = p;
            }
        }
    }

    return bestOpponent;
}



void Matching::terminateMatch(Match* match, Player* winner) {
    if (!match) return;

    match->endTime = std::chrono::steady_clock::now();

    Player* p1 = ObjectAccessor::instance().getPlayer(match->player1Id).get();
    Player* p2 = ObjectAccessor::instance().getPlayer(match->player2Id).get();
    if (!p1 || !p2) return;

    if (algorithm == Algorithm::TRUE_SKILL) {
        TrueSkill ts;

        // Cria ratings lvalue
        Rating r1{ p1->getMu(), p1->getSigma() };
        Rating r2{ p2->getMu(), p2->getSigma() };

        if (winner == p1) {
            ts.updateMatch(r1, r2); // r1 = winner, r2 = loser
        }
        else if (winner == p2) {
            ts.updateMatch(r2, r1); // r2 = winner, r1 = loser
        }
   
        // Grava de volta nos Players
        p1->updateSkill(r1.mu, r1.sigma);
        p2->updateSkill(r2.mu, r2.sigma);
    }

    // Reset status & match pointers
    p1->setStatus(Player::Status::IDLE);
    p2->setStatus(Player::Status::IDLE);
    p1->clearCurrentMatch();
    p2->clearCurrentMatch();

    std::cout << "Match terminated: " << p1->getId() << " vs " << p2->getId() << "\n";
}
