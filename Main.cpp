#include "Matching.h"
#include "ObjectAccessor.h"
#include <iostream>
#include <vector>
#include <memory>
#include <random>

int main() {
    // Create players
    std::vector<std::shared_ptr<Player>> players = {
        std::make_shared<Player>(1, Rank::BRONZE, "Luis"),
        std::make_shared<Player>(2, Rank::BRONZE, "Maria"),
        std::make_shared<Player>(3, Rank::BRONZE, "Joao"),
        std::make_shared<Player>(4, Rank::BRONZE, "Ana")
    };

    for (auto& p : players) {
        ObjectAccessor::instance().addPlayer(p);
    }

    Matching matchmaker(10);
    matchmaker.setMatchingAlgorithm(Algorithm::TRUE_SKILL);

    std::default_random_engine rng;
    std::uniform_int_distribution<int> dist(0, 1);

    const int epochs = 5;

    // Initial skill log
    std::cout << "=== Initial player skills ===\n";
    for (auto& p : players) {
        std::cout << p->getName() << " -> mu=" << p->getMu() << ", sigma=" << p->getSigma() << "\n";
    }

    for (int epoch = 1; epoch <= epochs; ++epoch) {
        std::cout << "\n=== Epoch " << epoch << " ===\n";

        // Place all IDLE players in the queue
        for (auto& p : players) {
            if (p->getStatus() == Player::Status::IDLE)
                matchmaker.placePlayerInQueue(p.get());
        }

        // Create matches while possible
        for (auto& p : players) {
            if (p->getStatus() == Player::Status::IN_QUEUE) {
                if (matchmaker.runMatchingAlgorithm(p.get())) {
                    Match* match = p->getCurrentMatch();

                    Player* p1 = ObjectAccessor::instance().getPlayer(match->player1Id).get();
                    Player* p2 = ObjectAccessor::instance().getPlayer(match->player2Id).get();

                    // Random winner
                    Player* winner = (dist(rng) == 0) ? p1 : p2;
                    Player* loser = (winner == p1) ? p2 : p1;

                    matchmaker.terminateMatch(match, winner);

                    std::cout << "Match result: " << winner->getName() << " won against " << loser->getName() << "\n";
                    std::cout << "-> " << p1->getName() << ": mu=" << p1->getMu() << ", sigma=" << p1->getSigma()
                        << " | " << p2->getName() << ": mu=" << p2->getMu() << ", sigma=" << p2->getSigma() << "\n";
                }
            }
        }
    }

    // Final skills log
    std::cout << "\n=== Final player skills ===\n";
    for (auto& p : players) {
        std::cout << p->getName() << " -> mu=" << p->getMu() << ", sigma=" << p->getSigma() << "\n";
    }

    return 0;
}
