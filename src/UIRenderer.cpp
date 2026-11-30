#include "UIRenderer.hpp"
#include "../libs/imgui/imgui.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace {
    struct FakeGradeRow {
        const char* nim;
        const char* nama;
        int modul1;
        int modul2;
        int modul3;
        const char* status;
    };
}

// ============================================================================
// PENCARIAN & AUTOCOMPLETE (TITIK INTEGRASI RED-BLACK TREE)
// ============================================================================
bool UIRenderer::searchDictionary(
    const std::vector<DictionaryEntry>& db,
    const std::string& rawQuery,
    bool isIndoToEng,
    const DictionaryEntry*& outEntry)
{
    std::string q = StringUtil::toLower(StringUtil::trim(rawQuery));
    if (q.empty()) {
        outEntry = nullptr;
        return false;
    }

    // [TODO: INTEGRASI RBT]
    // Ganti loop linear di bawah dengan pemanggilan Red-Black Tree:
    // if (isIndoToEng) return rbtIndoToEng.search(q, outTranslation, outGimmick);
    // else             return rbtEngToIndo.search(q, outTranslation, outGimmick);
    for (const auto& item : db) {
        std::string key = isIndoToEng ? StringUtil::toLower(item.indo) : StringUtil::toLower(item.eng);
        if (key == q) {
            outEntry = &item;
            return true;
        }
    }

    outEntry = nullptr;
    return false;
}

std::vector<const DictionaryEntry*> UIRenderer::getAutocompleteSuggestions(
    const std::vector<DictionaryEntry>& db,
    const std::string& rawPrefix,
    bool isIndoToEng)
{
    std::vector<const DictionaryEntry*> results;
    std::string prefix = StringUtil::toLower(StringUtil::trim(rawPrefix));
    if (prefix.empty()) {
        return results;
    }

    // [TODO: INTEGRASI RBT]
    // Ganti dengan in-order traversal prefix search pada RedBlackTree:
    // rbtAktif.collectPrefixMatches(prefix, results);
    for (const auto& item : db) {
        std::string key = isIndoToEng ? StringUtil::toLower(item.indo) : StringUtil::toLower(item.eng);
        if (key.find(prefix) != std::string::npos) {
            results.push_back(&item);
        }
    }
    return results;
}

void UIRenderer::executeSearch(
    AppState& state,
    const std::vector<DictionaryEntry>& db,
    const std::string& query)
{
    state.lastQuery = StringUtil::trim(query);
    state.hasSearched = !state.lastQuery.empty();
    state.showAutocomplete = false;

    if (!state.hasSearched) {
        state.foundResult = false;
        state.activeEntry = nullptr;
        return;
    }

    state.foundResult = searchDictionary(db, state.lastQuery, state.isIndoToEng, state.activeEntry);
}

// ============================================================================
// KOMPONEN VISUAL MODE KAMPUS
// ============================================================================
void UIRenderer::drawBinderBackground() {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 winPos  = ImGui::GetWindowPos();
    ImVec2 winSize = ImGui::GetWindowSize();

    // Garis horizontal biru tipis ala kertas binder kuliah (jarak 28px)
    const float lineSpacing = 28.0f;
    const ImU32 lineColor = IM_COL32(147, 197, 253, 85);
    for (float y = winPos.y + 42.0f; y < winPos.y + winSize.y; y += lineSpacing) {
        dl->AddLine(ImVec2(winPos.x, y), ImVec2(winPos.x + winSize.x, y), lineColor, 1.0f);
    }

    // Garis margin vertikal merah muda di sisi kiri
    const float marginX = winPos.x + 48.0f;
    dl->AddLine(
        ImVec2(marginX, winPos.y),
        ImVec2(marginX, winPos.y + winSize.y),
        IM_COL32(239, 68, 68, 95),
        1.5f
    );

    // Lubang ring binder dekoratif
    const float holeX = winPos.x + 22.0f;
    for (float y = winPos.y + 70.0f; y < winPos.y + winSize.y - 40.0f; y += 90.0f) {
        dl->AddCircleFilled(ImVec2(holeX, y), 7.5f, IM_COL32(228, 220, 204, 255));
        dl->AddCircle(ImVec2(holeX, y), 7.5f, IM_COL32(180, 168, 148, 220), 0, 1.2f);
    }
}

void UIRenderer::renderHeaderBar(AppState& state) {
    float availW = ImGui::GetContentRegionAvail().x;
    const float bossBtnW = 195.0f;

    ImGui::BeginGroup();
    ImGui::PushFont(ImGui::GetFont(), 26.0f);
    ImGui::TextColored(ImVec4(0.118f, 0.161f, 0.231f, 1.0f), "CAMPUS SURVIVAL GUIDE");
    ImGui::PopFont();
    ImGui::TextColored(ImVec4(0.350f, 0.400f, 0.480f, 1.0f),
        "Kamus Dwibahasa Derita Mahasiswa & Kuliah (Indonesia <-> English)");
    ImGui::EndGroup();

    ImGui::SameLine(ImGui::GetCursorPosX() + std::max(10.0f, availW - bossBtnW));
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 6.0f);

    // Tombol Merah Mencolok: PANIC BOSS KEY [F1]
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.863f, 0.149f, 0.149f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.937f, 0.267f, 0.267f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.725f, 0.110f, 0.110f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    if (ImGui::Button("PANIC BOSS KEY [F1]", ImVec2(bossBtnW, 40.0f))) {
        state.bossKeyActive = true;
    }
    ImGui::PopStyleColor(4);

    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Klik atau tekan F1 saat dosen lewat untuk menyamar jadi Excel!");
    }
}

void UIRenderer::renderSearchBar(AppState& state, const std::vector<DictionaryEntry>& db) {
    const float switchW    = 135.0f;
    const float searchBtnW = 135.0f;
    const float spacing    = ImGui::GetStyle().ItemSpacing.x;
    float inputW = std::max(180.0f, ImGui::GetContentRegionAvail().x - switchW - searchBtnW - spacing * 2.0f);

    // Tombol Switch Bahasa
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.145f, 0.388f, 0.922f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.231f, 0.510f, 0.965f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.114f, 0.306f, 0.847f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    const char* langLabel = state.isIndoToEng ? "[ ID -> EN ]" : "[ EN -> ID ]";
    if (ImGui::Button(langLabel, ImVec2(switchW, 34.0f))) {
        state.isIndoToEng = !state.isIndoToEng;
        if (state.hasSearched) {
            if (state.activeEntry != nullptr) {
                const std::string& flippedKey = state.isIndoToEng ? state.activeEntry->indo : state.activeEntry->eng;
                std::snprintf(state.searchBuf, sizeof(state.searchBuf), "%s", flippedKey.c_str());
                executeSearch(state, db, flippedKey);
            } else {
                executeSearch(state, db, state.searchBuf);
            }
        }
    }
    ImGui::PopStyleColor(4);

    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Klik untuk menukar arah terjemahan");
    }

    ImGui::SameLine();

    // Input Pencarian
    ImGui::SetNextItemWidth(inputW);
    const char* hintText = state.isIndoToEng
        ? "Ketik istilah kuliah (contoh: dospem, revisi, titip absen)..."
        : "Type campus term in English (e.g. thesis advisor, revision, approval)...";

    bool enterPressed = ImGui::InputTextWithHint(
        "##search_input",
        hintText,
        state.searchBuf,
        sizeof(state.searchBuf),
        ImGuiInputTextFlags_EnterReturnsTrue
    );

    if (ImGui::IsItemEdited()) {
        state.showAutocomplete = (std::strlen(state.searchBuf) > 0);
    }

    ImGui::SameLine();

    // Tombol Terjemahkan
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.145f, 0.388f, 0.922f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.231f, 0.510f, 0.965f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.114f, 0.306f, 0.847f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    bool btnClicked = ImGui::Button("Terjemahkan", ImVec2(searchBtnW, 34.0f));
    ImGui::PopStyleColor(4);

    if (enterPressed || btnClicked) {
        executeSearch(state, db, state.searchBuf);
    }

    // Autocomplete Dropdown
    if (state.showAutocomplete && std::strlen(state.searchBuf) > 0) {
        std::vector<const DictionaryEntry*> suggestions = getAutocompleteSuggestions(db, state.searchBuf, state.isIndoToEng);
        if (!suggestions.empty()) {
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(1.0f, 1.0f, 1.0f, 0.98f));
            float dropH = std::min(132.0f, static_cast<float>(suggestions.size()) * 32.0f + 12.0f);
            ImGui::BeginChild("##autocomplete_box", ImVec2(0.0f, dropH), ImGuiChildFlags_Borders);
            for (size_t i = 0; i < suggestions.size(); ++i) {
                const DictionaryEntry* item = suggestions[i];
                const std::string& mainWord  = state.isIndoToEng ? item->indo : item->eng;
                const std::string& transWord = state.isIndoToEng ? item->eng  : item->indo;

                std::string rowLabel = mainWord + "   ->   " + transWord + "##ac_" + std::to_string(i);
                if (ImGui::Selectable(rowLabel.c_str(), false)) {
                    std::snprintf(state.searchBuf, sizeof(state.searchBuf), "%s", mainWord.c_str());
                    executeSearch(state, db, mainWord);
                }
            }
            ImGui::EndChild();
            ImGui::PopStyleColor();
        }
    }

    // Quick-Pick Chips
    ImGui::Spacing();
    ImGui::TextColored(ImVec4(0.38f, 0.43f, 0.50f, 1.0f), "Kata Populer:");
    for (size_t i = 0; i < db.size(); ++i) {
        const std::string& chipWord = state.isIndoToEng ? db[i].indo : db[i].eng;
        float chipW = ImGui::CalcTextSize(chipWord.c_str()).x + 22.0f;

        if (i == 0 || ImGui::GetContentRegionAvail().x >= chipW + 10.0f) {
            ImGui::SameLine();
        }

        std::string btnId = chipWord + "##chip_" + std::to_string(i);
        if (ImGui::SmallButton(btnId.c_str())) {
            std::snprintf(state.searchBuf, sizeof(state.searchBuf), "%s", chipWord.c_str());
            executeSearch(state, db, chipWord);
        }
    }
}

void UIRenderer::renderStickyNotePanel(const AppState& state, float width, float height) {
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(1.000f, 0.953f, 0.580f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.830f, 0.720f, 0.300f, 1.00f));
    ImGui::BeginChild("##StickyNotePanel", ImVec2(width, height), ImGuiChildFlags_Borders);
    {
        // Dekorasi selotip di bagian atas sticky note
        ImDrawList* noteDl = ImGui::GetWindowDrawList();
        ImVec2 notePos  = ImGui::GetWindowPos();
        ImVec2 noteSize = ImGui::GetWindowSize();
        const float tapeW = 86.0f;
        float tapeX = notePos.x + (noteSize.x - tapeW) * 0.5f;
        noteDl->AddRectFilled(
            ImVec2(tapeX, notePos.y + 4.0f),
            ImVec2(tapeX + tapeW, notePos.y + 18.0f),
            IM_COL32(255, 255, 255, 165),
            2.0f
        );

        ImGui::Dummy(ImVec2(0.0f, 14.0f));
        ImGui::TextColored(ImVec4(0.55f, 0.40f, 0.08f, 1.0f), "STICKY NOTE TERJEMAHAN");
        ImGui::Separator();
        ImGui::Spacing();

        if (!state.hasSearched) {
            ImGui::PushFont(ImGui::GetFont(), 20.0f);
            ImGui::TextWrapped("Halo, Pejuang SKS!");
            ImGui::PopFont();
            ImGui::Spacing();
            ImGui::TextWrapped(
                "Ketik istilah dunia perkuliahan di kolom pencarian atas untuk melihat "
                "padanan bahasa Inggris/Indonesia beserta catatan derita mahasiswa."
            );
            ImGui::Spacing();
            ImGui::BulletText("Klik [ ID -> EN ] untuk balik arah bahasa.");
            ImGui::BulletText("Tekan F1 kapan saja untuk Boss Key Excel.");
        }
        else if (state.foundResult && state.activeEntry != nullptr) {
            const DictionaryEntry* e = state.activeEntry;
            const std::string& sourceWord = state.isIndoToEng ? e->indo : e->eng;
            const std::string& targetWord = state.isIndoToEng ? e->eng  : e->indo;

            ImGui::TextColored(ImVec4(0.45f, 0.35f, 0.12f, 1.0f),
                state.isIndoToEng ? "INDONESIA -> ENGLISH" : "ENGLISH -> INDONESIA");
            ImGui::Text("Kata Dicari: %s", sourceWord.c_str());

            ImGui::Spacing();
            ImGui::PushFont(ImGui::GetFont(), 28.0f);
            ImGui::TextColored(ImVec4(0.118f, 0.161f, 0.231f, 1.0f), "%s", targetWord.c_str());
            ImGui::PopFont();

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::TextColored(ImVec4(0.45f, 0.35f, 0.12f, 1.0f), "Catatan Kampus:");
            ImGui::TextWrapped("%s", e->campusNote.c_str());

            ImGui::Spacing();
            ImGui::TextColored(ImVec4(0.45f, 0.35f, 0.12f, 1.0f), "Contoh Kalimat:");
            ImGui::TextWrapped("%s", e->exampleSentence.c_str());

            // Badge Simulasi Node Red-Black Tree
            ImGui::Spacing();
            ImGui::Spacing();
            bool isRedNode = (e->mockRbtColor == "RED");
            ImVec4 badgeCol = isRedNode
                ? ImVec4(0.863f, 0.149f, 0.149f, 1.0f)
                : ImVec4(0.118f, 0.161f, 0.231f, 1.0f);

            ImGui::PushStyleColor(ImGuiCol_Button, badgeCol);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, badgeCol);
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, badgeCol);
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
            char badgeText[96];
            std::snprintf(badgeText, sizeof(badgeText),
                          "[RBT Node: %s | Depth: %d]",
                          e->mockRbtColor.c_str(), e->mockRbtDepth);
            ImGui::Button(badgeText);
            ImGui::PopStyleColor(4);
        }
        else {
            ImGui::PushFont(ImGui::GetFont(), 20.0f);
            ImGui::TextColored(ImVec4(0.78f, 0.14f, 0.14f, 1.0f), "Istilah Tidak Ditemukan!");
            ImGui::PopFont();
            ImGui::Spacing();
            ImGui::TextWrapped(
                "Kata \"%s\" belum ada di catatan kuliah (%s).",
                state.lastQuery.c_str(),
                state.isIndoToEng ? "Mode ID -> EN" : "Mode EN -> ID"
            );
            ImGui::Spacing();
            ImGui::TextWrapped("Tips: Periksa ejaan, coba tukar arah bahasa, atau klik tombol Kata Populer di atas.");
        }
    }
    ImGui::EndChild();
    ImGui::PopStyleColor(2);
}

void UIRenderer::renderEasterEggPanel(
    const AppState& state,
    SDL_Renderer* renderer,
    float width,
    float height)
{
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(1.000f, 0.996f, 0.985f, 0.98f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.700f, 0.650f, 0.560f, 1.00f));
    ImGui::BeginChild("##EasterEggStage", ImVec2(width, height), ImGuiChildFlags_Borders);
    {
        if (!state.hasSearched) {
            ImGui::Spacing();
            ImGui::PushFont(ImGui::GetFont(), 19.0f);
            ImGui::TextColored(ImVec4(0.145f, 0.388f, 0.922f, 1.0f), "EASTER EGG & GIMMICK STAGE");
            ImGui::PopFont();
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::TextWrapped(
                "Area ini memanggil EasterEgg::renderUI() secara polimorfik untuk menampilkan "
                "meme, audio horor, animasi teks panik, dan interaksi rahasia."
            );
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(0.42f, 0.46f, 0.53f, 1.0f),
                "Coba klik Quick-Pick Chips di atas (misalnya: dospem, revisi, acc, atau wisuda)!"
            );
        }
        else if (!state.foundResult || state.activeEntry == nullptr) {
            ImGui::Spacing();
            ImGui::PushFont(ImGui::GetFont(), 20.0f);
            ImGui::TextColored(ImVec4(0.75f, 0.25f, 0.20f, 1.0f), "[ 404: GIMMICK TIDAK DITEMUKAN ]");
            ImGui::PopFont();
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::TextWrapped(
                "Tidak ada Easter Egg yang terpicu untuk kata ini. "
                "Mungkin kamu salah ketik atau sedang terlalu ngantuk habis begadang?"
            );
        }
        else {
            ImGui::TextColored(ImVec4(0.863f, 0.149f, 0.149f, 1.0f),
                "[ EASTER EGG AKTIF: %s ]",
                state.activeEntry->gimmickTag.c_str()
            );
            ImGui::Separator();
            ImGui::Spacing();

            // Pemanggilan OOP Polymorphism bersih tanpa if-else!
            if (state.activeEntry->gimmick != nullptr) {
                state.activeEntry->gimmick->renderUI(renderer);
            } else {
                ImGui::TextDisabled("Kata ini belum memiliki aksi Easter Egg khusus.");
            }
        }
    }
    ImGui::EndChild();
    ImGui::PopStyleColor(2);
}

void UIRenderer::renderCampusMode(
    AppState& state,
    const std::vector<DictionaryEntry>& db,
    SDL_Renderer* renderer)
{
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowSize(io.DisplaySize);

    ImGuiWindowFlags winFlags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("##CampusSurvivalWindow", nullptr, winFlags);

    drawBinderBackground();
    ImGui::Indent(44.0f);

    renderHeaderBar(state);
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    renderSearchBar(state, db);
    ImGui::Spacing();
    ImGui::Spacing();

    // Area Konten Utama: 45% Sticky Note | 55% Easter Egg Stage
    const float footerReserveH = 38.0f;
    float contentH = std::max(260.0f, ImGui::GetContentRegionAvail().y - footerReserveH);
    float totalW   = ImGui::GetContentRegionAvail().x;
    const float colGap = 14.0f;
    float leftW    = (totalW - colGap) * 0.45f;
    float rightW   = (totalW - colGap) * 0.55f;

    renderStickyNotePanel(state, leftW, contentH);
    ImGui::SameLine(0.0f, colGap);
    renderEasterEggPanel(state, renderer, rightW, contentH);

    // Footer Status Bar
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::TextColored(ImVec4(0.35f, 0.40f, 0.48f, 1.0f),
        "Kosakata Dimuat: %zu istilah   |   Struktur Data: Red-Black Tree (Mockup Mode)   |   Shortcut: [F1] Panic Boss Key",
        db.size()
    );

    ImGui::Unindent(44.0f);
    ImGui::End();
}

// ============================================================================
// MODE 2: PANIC BOSS KEY (KAMUFLASE SPREADSHEET EXCEL PALSU)
// ============================================================================
void UIRenderer::renderExcelBossMode(AppState& state) {
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowSize(io.DisplaySize);

    ImGuiWindowFlags winFlags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoCollapse;

    ImGui::Begin("##FakeExcelWindow", nullptr, winFlags);

    ImDrawList* dl = ImGui::GetWindowDrawList();
    float winW = io.DisplaySize.x;

    // 1. Header Hijau Microsoft Excel (#217346)
    const float headerH = 34.0f;
    dl->AddRectFilled(ImVec2(0.0f, 0.0f), ImVec2(winW, headerH), IM_COL32(33, 115, 70, 255));
    ImGui::SetCursorPos(ImVec2(14.0f, 8.0f));
    ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f),
        "AutoSave [ON]   |   Rekap_Praktikum_Struktur_Data_2026.xlsx  -  Excel");

    // 2. Fake Ribbon Menu Bar
    const float ribbonY = headerH;
    const float ribbonH = 28.0f;
    dl->AddRectFilled(ImVec2(0.0f, ribbonY), ImVec2(winW, ribbonY + ribbonH), IM_COL32(243, 243, 243, 255));
    dl->AddLine(ImVec2(0.0f, ribbonY + ribbonH), ImVec2(winW, ribbonY + ribbonH), IM_COL32(210, 210, 210, 255), 1.0f);

    ImGui::SetCursorPos(ImVec2(14.0f, ribbonY + 6.0f));
    ImGui::TextColored(ImVec4(0.129f, 0.451f, 0.275f, 1.0f), "File");
    ImGui::SameLine(0.0f, 20.0f);
    ImGui::Text("Home      Insert      Page Layout      Formulas      Data      Review      View      Help");

    // 3. Fake Formula Bar
    const float formulaY = ribbonY + ribbonH;
    const float formulaH = 30.0f;
    dl->AddRectFilled(ImVec2(0.0f, formulaY), ImVec2(winW, formulaY + formulaH), IM_COL32(252, 252, 252, 255));
    dl->AddLine(ImVec2(0.0f, formulaY + formulaH), ImVec2(winW, formulaY + formulaH), IM_COL32(205, 205, 205, 255), 1.0f);

    ImGui::SetCursorPos(ImVec2(12.0f, formulaY + 6.0f));
    ImGui::TextDisabled("F12");
    ImGui::SameLine(0.0f, 26.0f);
    ImGui::TextDisabled("fx");
    ImGui::SameLine(0.0f, 16.0f);
    ImGui::Text("=IF(AVERAGE(C2:E11)>=75, \"LULUS PRAKTIKUM\", \"REMEDIAL\")");

    // 4. Tabel Spreadsheet Palsu
    ImGui::SetCursorPos(ImVec2(0.0f, formulaY + formulaH + 2.0f));
    const float bottomBarH = 32.0f;
    float tableH = std::max(180.0f, io.DisplaySize.y - (formulaY + formulaH + bottomBarH + 4.0f));

    static const FakeGradeRow rows[] = {
        {"11241001", "Aditya Pratama",      88, 92, 90, "LULUS"},
        {"11241007", "Bagas Saputra",       80, 78, 84, "LULUS"},
        {"11241014", "Citra Lestari",       95, 91, 94, "LULUS"},
        {"11241022", "Dimas Ramadhan",      76, 82, 79, "LULUS"},
        {"11241029", "Eka Putri Wulandari", 90, 89, 93, "LULUS"},
        {"11241035", "Fajar Nugroho",       72, 75, 81, "LULUS"},
        {"11241041", "Gita Permata",        85, 88, 86, "LULUS"},
        {"11241048", "Hendra Wijaya",       79, 83, 80, "LULUS"},
        {"11241053", "Intan Maharani",      92, 94, 91, "LULUS"},
        {"11241060", "Joko Susanto",        84, 80, 87, "LULUS"}
    };

    ImGuiTableFlags tableFlags =
        ImGuiTableFlags_Borders |
        ImGuiTableFlags_RowBg |
        ImGuiTableFlags_ScrollY |
        ImGuiTableFlags_Resizable;

    if (ImGui::BeginTable("##ExcelSpreadsheetTable", 7, tableFlags, ImVec2(winW, tableH))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn(" ", ImGuiTableColumnFlags_WidthFixed, 38.0f);
        ImGui::TableSetupColumn("A  (NIM)", ImGuiTableColumnFlags_WidthFixed, 120.0f);
        ImGui::TableSetupColumn("B  (Nama Mahasiswa)", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("C  (Modul 1 - Pointer)", ImGuiTableColumnFlags_WidthFixed, 165.0f);
        ImGui::TableSetupColumn("D  (Modul 2 - BST/RBT)", ImGuiTableColumnFlags_WidthFixed, 165.0f);
        ImGui::TableSetupColumn("E  (Modul 3 - OOP GUI)", ImGuiTableColumnFlags_WidthFixed, 165.0f);
        ImGui::TableSetupColumn("F  (Status)", ImGuiTableColumnFlags_WidthFixed, 110.0f);
        ImGui::TableHeadersRow();

        const int rowCount = static_cast<int>(sizeof(rows) / sizeof(rows[0]));
        int sum1 = 0, sum2 = 0, sum3 = 0;

        for (int r = 0; r < rowCount; ++r) {
            sum1 += rows[r].modul1;
            sum2 += rows[r].modul2;
            sum3 += rows[r].modul3;

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0); ImGui::TextDisabled("%d", r + 2);
            ImGui::TableSetColumnIndex(1); ImGui::Text("%s", rows[r].nim);
            ImGui::TableSetColumnIndex(2); ImGui::Text("%s", rows[r].nama);
            ImGui::TableSetColumnIndex(3); ImGui::Text("%d", rows[r].modul1);
            ImGui::TableSetColumnIndex(4); ImGui::Text("%d", rows[r].modul2);
            ImGui::TableSetColumnIndex(5); ImGui::Text("%d", rows[r].modul3);
            ImGui::TableSetColumnIndex(6);
            ImGui::TextColored(ImVec4(0.10f, 0.45f, 0.22f, 1.0f), "%s", rows[r].status);
        }

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextDisabled("%d", rowCount + 2);
        ImGui::TableSetColumnIndex(1); ImGui::Text("TOTAL");
        ImGui::TableSetColumnIndex(2); ImGui::Text("Rata-Rata Kelas Praktikum Struktur Data");
        ImGui::TableSetColumnIndex(3); ImGui::Text("%.1f", static_cast<float>(sum1) / rowCount);
        ImGui::TableSetColumnIndex(4); ImGui::Text("%.1f", static_cast<float>(sum2) / rowCount);
        ImGui::TableSetColumnIndex(5); ImGui::Text("%.1f", static_cast<float>(sum3) / rowCount);
        ImGui::TableSetColumnIndex(6); ImGui::Text("VERIFIED");

        ImGui::EndTable();
    }

    // 5. Bottom Sheet Tab Bar + Tombol Kembali
    float bottomY = io.DisplaySize.y - bottomBarH;
    dl->AddRectFilled(ImVec2(0.0f, bottomY), ImVec2(winW, io.DisplaySize.y), IM_COL32(238, 238, 238, 255));
    dl->AddLine(ImVec2(0.0f, bottomY), ImVec2(winW, bottomY), IM_COL32(205, 205, 205, 255), 1.0f);

    ImGui::SetCursorPos(ImVec2(12.0f, bottomY + 6.0f));
    ImGui::TextColored(ImVec4(0.129f, 0.451f, 0.275f, 1.0f), "[ Rekap_Nilai ]");
    ImGui::SameLine(0.0f, 14.0f);
    ImGui::TextDisabled("Presensi_Lab    |    Evaluasi_RBT    |    Ready");

    const float returnBtnW = 148.0f;
    ImGui::SetCursorPos(ImVec2(winW - returnBtnW - 8.0f, bottomY + 4.0f));
    if (ImGui::SmallButton("[ESC / F1] Kembali")) {
        state.bossKeyActive = false;
    }

    ImGui::End();
}