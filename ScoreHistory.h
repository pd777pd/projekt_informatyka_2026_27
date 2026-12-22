#pragma once
#include <cstddef>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

struct ScoreEntry {
    int level;
    int score;
};

class ScoreHistory {
public:
    static constexpr std::size_t MAX_ENTRIES = 3;

private:
    std::vector<ScoreEntry> m_entries; // indeks 0 = najnowsza gra

    static bool isValidEntry(int level, int score) {
        return level >= 1 && level <= 3 && score >= 0;
    }

public:
    bool addResult(int level, int score) {
        if (!isValidEntry(level, score)) {
            return false;
        }

        m_entries.insert(m_entries.begin(), ScoreEntry{level, score});
        if (m_entries.size() > MAX_ENTRIES) {
            m_entries.resize(MAX_ENTRIES);
        }
        return true;
    }

    const std::vector<ScoreEntry>& getEntries() const {
        return m_entries;
    }

    void clear() {
        m_entries.clear();
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        file << "SCORES_COUNT " << m_entries.size() << "\n";
        for (const auto& entry : m_entries) {
            file << entry.level << " " << entry.score << "\n";
        }

        file.flush();
        return file.good();
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        std::string label;
        int count = 0;
        if (!(file >> label >> count) ||
            label != "SCORES_COUNT" ||
            count < 0 ||
            static_cast<std::size_t>(count) > MAX_ENTRIES) {
            return false;
        }

        std::vector<ScoreEntry> tempEntries;
        tempEntries.reserve(static_cast<std::size_t>(count));
        for (int i = 0; i < count; ++i) {
            ScoreEntry entry{};
            if (!(file >> entry.level >> entry.score) ||
                !isValidEntry(entry.level, entry.score)) {
                return false;
            }
            tempEntries.push_back(entry);
        }

        m_entries = std::move(tempEntries);
        return true;
    }
};