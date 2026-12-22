#pragma once
#include <SFML/System/Vector2.hpp>
#include <fstream>
#include <string>
#include <utility>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData {
    float x;
    float y;
    int hp;
    int initialHp;
};

class GameStateSnapshot {
private:
    sf::Vector2f paddlePosition{};
    sf::Vector2f ballPosition{};
    sf::Vector2f ballVelocity{};
    int level = 2;
    int score = 0;
    std::vector<BlockData> blocks;

public:
    void capture(const Paletka& paddle,
                 const Pilka& ball,
                 const std::vector<Stone>& stones,
                 int currentLevel,
                 int currentScore) {
        blocks.clear();

        paddlePosition = {paddle.getX(), paddle.getY()};
        ballPosition   = {ball.getX(), ball.getY()};
        ballVelocity   = {ball.getVx(), ball.getVy()};
        level          = currentLevel;
        score          = currentScore;

        blocks.reserve(stones.size());
        for (const auto& stone : stones) {
            sf::Vector2f pos = stone.getPosition();
            blocks.push_back(BlockData{pos.x, pos.y, stone.getHP(), stone.getInitialHP()});
        }
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream SaveGame(filename);
        if (!SaveGame.is_open()) {
            return false;
        }

        SaveGame << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
        SaveGame << "BALL " << ballPosition.x << " " << ballPosition.y << " "
                 << ballVelocity.x << " " << ballVelocity.y << "\n";
        SaveGame << "LEVEL " << level << "\n";
        SaveGame << "SCORE " << score << "\n";
        SaveGame << "BLOCKS_COUNT " << blocks.size() << "\n";

        for (const auto& block : blocks) {
            SaveGame << block.x << " " << block.y << " "
                     << block.hp << " " << block.initialHp << "\n";
        }

        SaveGame.flush();
        return SaveGame.good();
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        sf::Vector2f tempPaddle{};
        sf::Vector2f tempBall{};
        sf::Vector2f tempVel{};
        int tempLevel = 2;
        int tempScore = 0;
        int blocksCount = 0;
        std::string label;

        if (!(file >> label >> tempPaddle.x >> tempPaddle.y) || label != "PADDLE") {
            return false;
        }

        if (!(file >> label >> tempBall.x >> tempBall.y >> tempVel.x >> tempVel.y) ||
            label != "BALL") {
            return false;
        }

        if (!(file >> label >> tempLevel) ||
            label != "LEVEL" ||
            tempLevel < 1 || tempLevel > 3) {
            return false;
        }

        if (!(file >> label >> tempScore) || label != "SCORE" || tempScore < 0) {
            return false;
        }

        if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT" || blocksCount < 0) {
            return false;
        }

        std::vector<BlockData> tempBlocks;
        for (int i = 0; i < blocksCount; ++i) {
            BlockData data{};
            if (!(file >> data.x >> data.y >> data.hp >> data.initialHp) ||
                data.hp < 0 || data.initialHp < 0 || data.initialHp < data.hp) {
                return false;
            }
            tempBlocks.push_back(data);
        }

        paddlePosition = tempPaddle;
        ballPosition   = tempBall;
        ballVelocity   = tempVel;
        level          = tempLevel;
        score          = tempScore;
        blocks         = std::move(tempBlocks);
        return true;
    }

    void apply(Paletka& paddle,
               Pilka& ball,
               std::vector<Stone>& stones,
               const sf::Vector2f& blockSize,
               int& targetLevel,
               int& targetScore) const {
        paddle.setPosition(paddlePosition);
        ball.setPosition(ballPosition);
        ball.setVelocity(ballVelocity);
        targetLevel = level;
        targetScore = score;

        stones.clear();
        stones.reserve(blocks.size());
        for (const auto& data : blocks) {
            stones.emplace_back(sf::Vector2f{data.x, data.y}, blockSize, data.hp, data.initialHp);
        }
    }

    int getLevel() const { return level; }
    int getScore() const { return score; }
};