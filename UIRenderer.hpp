#pragma once

#include <SDL.h>
#include <cstddef>
#include <string>
#include <vector>
#include "AppModels.hpp"
#include "RedBlackTree.hpp"

/**
 * ============================================================================
 * UI RENDERER: MODUL ANTARMUKA DEAR IMGUI (CAMPUS MODE & EXCEL BOSS KEY)
 * ============================================================================
 */
class UIRenderer {
public:
    static void renderCampusMode(
        AppState& state,
        const RedBlackTree& rbtIndoToEng,
        const RedBlackTree& rbtEngToIndo,
        const std::vector<QuickPickItem>& quickPicks,
        SDL_Renderer* renderer
    );

    static void renderExcelBossMode(AppState& state);

    static void executeSearch(
        AppState& state,
        const RedBlackTree& rbtIndoToEng,
        const RedBlackTree& rbtEngToIndo,
        const std::string& query
    );

private:
    static void drawBinderBackground();
    static void renderHeaderBar(AppState& state);
    static void renderSearchBar(
        AppState& state,
        const RedBlackTree& rbtIndoToEng,
        const RedBlackTree& rbtEngToIndo,
        const std::vector<QuickPickItem>& quickPicks
    );
    static void renderStickyNotePanel(const AppState& state, float width, float height);
    static void renderEasterEggPanel(const AppState& state, SDL_Renderer* renderer, float width, float height);

    static RedBlackTree::SearchResult searchDictionary(
        const RedBlackTree& activeTree,
        const std::string& rawQuery
    );

    static std::vector<RedBlackTree::Node*> getAutocompleteSuggestions(
        const RedBlackTree& activeTree,
        const std::string& rawPrefix,
        std::size_t maxResults = 8
    );
};