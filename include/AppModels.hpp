#pragma once

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include "EasterEgg.hpp"

/**
 * ============================================================================
 * MODEL DATA & STATE APLIKASI (CAMPUS SURVIVAL GUIDE)
 * ============================================================================
 * Dilarang menggunakan std::map / std::unordered_map / std::set.
 */
struct DictionaryEntry {
    std::string indo;
    std::string eng;
    std::string campusNote;
    std::string exampleSentence;
    std::string gimmickTag;
    std::string mockRbtColor; // "RED" atau "BLACK" (simulasi sebelum RBT)
    int mockRbtDepth = 0;
    EasterEgg* gimmick = nullptr; // Non-owning pointer ke objek polimorfik EasterEgg
};

struct AppState {
    char searchBuf[128]           = "";
    std::string lastQuery         = "";
    bool isIndoToEng              = true;
    bool hasSearched              = false;
    bool foundResult              = false;
    bool showAutocomplete         = false;
    bool bossKeyActive            = false;
    bool prevBossKeyActive        = false;
    const DictionaryEntry* activeEntry = nullptr;
};

namespace StringUtil {
    inline std::string toLower(const std::string& input) {
        std::string result = input;
        std::transform(result.begin(), result.end(), result.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return result;
    }

    inline std::string trim(const std::string& input) {
        size_t start = 0;
        while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
            ++start;
        }
        size_t end = input.size();
        while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
            --end;
        }
        return input.substr(start, end - start);
    }
}