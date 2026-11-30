#pragma once

#include <SDL.h>
#include <string>
#include <vector>
#include "AppModels.hpp"

/**
 * ============================================================================
 * UI RENDERER: MODUL ANTARMUKA DEAR IMGUI (CAMPUS MODE & EXCEL BOSS KEY)
 * ============================================================================
 */
class UIRenderer {
public:
    static void renderCampusMode(
        AppState& state,
        const std::vector<DictionaryEntry>& db,
        SDL_Renderer* renderer
    );

    static void renderExcelBossMode(AppState& state);

    static void executeSearch(
        AppState& state,
        const std::vector<DictionaryEntry>& db,
        const std::string& query
    );

private:
    static void drawBinderBackground();
    static void renderHeaderBar(AppState& state);
    static void renderSearchBar(AppState& state, const std::vector<DictionaryEntry>& db);
    static void renderStickyNotePanel(const AppState& state, float width, float height);
    static void renderEasterEggPanel(const AppState& state, SDL_Renderer* renderer, float width, float height);

    static bool searchDictionary(
        const std::vector<DictionaryEntry>& db,
        const std::string& rawQuery,
        bool isIndoToEng,
        const DictionaryEntry*& outEntry
    );

    static std::vector<const DictionaryEntry*> getAutocompleteSuggestions(
        const std::vector<DictionaryEntry>& db,
        const std::string& rawPrefix,
        bool isIndoToEng
    );
};