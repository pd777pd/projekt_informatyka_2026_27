#pragma once
#include <SFML/System/Vector2.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include <fstream>

struct BlockData {
    float x;
    float y;
    int hp;
};

class GameStateSnapshot {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    void capture(const Paletka& paddle,
                 const Pilka& ball,
                 const std::vector<Stone>& stones) {
        blocks.clear();

        paddlePosition = {paddle.getX(), paddle.getY()};
        ballPosition   = {ball.getX(), ball.getY()};
        ballVelocity = {ball.getVx(), ball.getVy()};

        blocks.reserve(stones.size());
        for (const auto& stone : stones) {
            sf::Vector2f pos = stone.getPosition();
            blocks.push_back(BlockData{pos.x, pos.y, stone.getHP()});
        }
    }
    
    bool saveToFile(const std::string& filename){
        std::ofstream SaveGame(filename);
        if (!SaveGame.is_open()) return false;

        SaveGame << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
        SaveGame << "BALL " << ballPosition.x << " " << ballPosition.y << " "
                << ballVelocity.x << " " << ballVelocity.y << "\n";
        SaveGame << "BLOCKS_COUNT " << blocks.size() << "\n";

        for (const auto& block : blocks) {
            SaveGame << block.x << " " << block.y << " " << block.hp << "\n";
        }

        SaveGame.close();
        return true;
    }

    bool loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    std::string label;
    int blocksCount = 0;

    // 1. Paletka: PADDLE x y
    if (!(file >> label >> paddlePosition.x >> paddlePosition.y) || label != "PADDLE") {
        return false;
    }

    // 2. Piłka: BALL x y vx vy
    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) || label != "BALL") {
        return false;
    }

    // 3. Liczba bloków: BLOCKS_COUNT n
    if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT" || blocksCount < 0) {
        return false;
    }

    // 4. Bloki: x y hp
    blocks.clear();
    blocks.reserve(blocksCount);
    for (int i = 0; i < blocksCount; ++i) {
        BlockData data{};
        if (!(file >> data.x >> data.y >> data.hp)) {
            return false;
        }
        blocks.push_back(data);
    }

    return true;
    }

    // Opcja A: najprostsza — wpisujesz rozmiar klocka z Twojej gry (np. {60.f, 20.f})
    void apply(Paletka& paddle, Pilka& ball, std::vector<Stone>& stones, const sf::Vector2f& blockSize) const {
        paddle.setPosition(paddlePosition);
        ball.setPosition(ballPosition);
        ball.setVelocity(ballVelocity);

        stones.clear();
        stones.reserve(blocks.size());
        for (const auto& data : blocks) {
            stones.emplace_back(sf::Vector2f{data.x, data.y}, blockSize, data.hp);
        }
    }


};