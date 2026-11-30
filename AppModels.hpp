#pragma once

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include "EasterEgg.hpp"
#include "RedBlackTree.hpp"

/**
 * ============================================================================
 * MODEL DATA & STATE APLIKASI (CAMPUS SURVIVAL GUIDE)
 * ============================================================================
 * Dilarang menggunakan std::map / std::unordered_map / std::set.
 */

// Label ringan khusus untuk tombol pintasan "Kata Populer" (Quick-Pick Chips).
// Seluruh data kamus, pencarian, autocomplete, dan metadata RBT tetap 100% dari RedBlackTree.
struct QuickPickItem {
    std::string indo;
    std::string eng;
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
    RedBlackTree::SearchResult activeResult;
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