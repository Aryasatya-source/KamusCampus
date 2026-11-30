#include <fstream>
#include <sstream>
#include <string>
#include <SDL.h>
#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#define STB_IMAGE_IMPLEMENTATION
#include "CampusEggs.hpp"

#include "AppModels.hpp"
#include "ThemeHelper.hpp"
#include "UIRenderer.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

// Membuat objek gimmick berdasarkan tag dari file dataset.
static EasterEgg* createGimmick(const std::string& tag) {
    if (tag == "dospem") return new DospemEgg();
    if (tag == "revisi") return new RevisiEgg();
    if (tag == "titip_absen") return new TitipAbsenEgg();
    if (tag == "skripsi") return new SkripsiEgg();
    if (tag == "acc") return new AccRunawayEgg();
    if (tag == "deadline") return new DeadlineEgg();
    if (tag == "sks") return new SksEgg();
    if (tag == "wisuda") return new WisudaEgg();

    if (tag == "semhas")
        return new ImageMemeEgg("assets/images/semhas.jpeg");
    if (tag == "plagiasi")
        return new ImageMemeEgg("assets/images/plagiasi.jpeg");
    if (tag == "krs")
        return new ImageMemeEgg("assets/images/krs.jpeg");
    if (tag == "ipk")
        return new ImageMemeEgg("assets/images/ipk.jpeg");
    if (tag == "begadang")
        return new ImageMemeEgg("assets/images/begadang.jpeg");
    if (tag == "praktikum")
        return new ImageMemeEgg("assets/images/praktikum.jpeg");
    if (tag == "asdos")
        return new ImageMemeEgg("assets/images/asdos.jpeg");

    if (tag == "audio_horror")
        return new AudioAlertEgg("assets/sounds/horror.wav", "Horror");
    if (tag == "audio_sad")
        return new AudioAlertEgg("assets/sounds/sad.wav", "Sad");
    if (tag == "audio_success")
        return new AudioAlertEgg("assets/sounds/succes.wav", "Success");
    if (tag == "audio_warning")
        return new AudioAlertEgg("assets/sounds/warning.wav", "Warning");

    return nullptr;
}

// Mempertahankan metadata warna dan kedalaman RBT sementara sebelum integrasi RBT.
static void setMockRbtMetadata(DictionaryEntry& entry) {
    const std::string& tag = entry.gimmickTag;

    if (tag == "dospem" || tag == "titip_absen" ||
        tag == "acc" || tag == "sks" ||
        tag == "plagiasi" || tag == "ipk" ||
        tag == "praktikum" || tag == "audio_horror" ||
        tag == "audio_success") {
        entry.mockRbtColor = "BLACK";
    } else {
        entry.mockRbtColor = "RED";
    }

    if (tag == "dospem" || tag == "audio_horror" ||
        tag == "audio_sad" || tag == "audio_success" ||
        tag == "audio_warning") {
        entry.mockRbtDepth = 1;
    } else if (tag == "skripsi" || tag == "deadline" ||
               tag == "acc" || tag == "wisuda") {
        entry.mockRbtDepth = 3;
    } else {
        entry.mockRbtDepth = 2;
    }
}

// Membaca dataset dari file teks dengan format lima kolom (dipisah '|').
static bool loadDatasetFromFile(
    const std::string& path,
    std::vector<DictionaryEntry>& database,
    std::vector<EasterEgg*>& ownedEggs
) {
    std::ifstream file(path);

    if (!file.is_open()) {
        std::cerr << "Gagal membuka file dataset: " << path << '\n';
        return false;
    }

    std::string line;
    size_t lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;

        if (StringUtil::trim(line).empty()) {
            continue;
        }

        std::stringstream stream(line);
        std::vector<std::string> fields;
        std::string field;

        while (std::getline(stream, field, '|')) {
            fields.push_back(StringUtil::trim(field));
        }

        if (fields.size() != 5) {
            std::cerr << "Format dataset salah pada baris "
                      << lineNumber << '\n';
            continue;
        }

        DictionaryEntry entry;
        entry.indo = fields[0];
        entry.eng = fields[1];
        entry.campusNote = fields[2];
        entry.exampleSentence = fields[3];
        entry.gimmickTag = fields[4];

        entry.gimmick = createGimmick(entry.gimmickTag);

        if (entry.gimmick != nullptr) {
            ownedEggs.push_back(entry.gimmick);
        } else {
            std::cerr << "Gimmick tidak dikenali: "
                      << entry.gimmickTag << '\n';
        }

        setMockRbtMetadata(entry);
        database.push_back(entry);
    }

    std::cout << "Berhasil memuat " << database.size()
              << " entri dari " << path << '\n';

    return !database.empty();
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        std::cerr << "Error SDL_Init: " << SDL_GetError() << "\n";
        return -1;
    }

    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        std::cerr << "Peringatan: Audio tidak tersedia: "
                  << SDL_GetError() << "\n";
    }

    SDL_WindowFlags windowFlags = static_cast<SDL_WindowFlags>(
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
    );

    SDL_Window* window = SDL_CreateWindow(
        "Campus Survival Guide - Kamus Gimmick C++",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1080,
        700,
        windowFlags
    );

    if (window == nullptr) {
        std::cerr << "Error SDL_CreateWindow: " << SDL_GetError() << "\n";
        SDL_Quit();
        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED
    );

    if (renderer == nullptr) {
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    }

    if (renderer == nullptr) {
        std::cerr << "Error SDL_CreateRenderer: " << SDL_GetError() << "\n";
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    // Inisialisasi Dear ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.IniFilename = nullptr;
    io.Fonts->AddFontDefaultVector();

    ThemeHelper::applyCampusTheme();

    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);

    // Manajemen objek EasterEgg
    std::vector<EasterEgg*> ownedEggs;
    std::vector<DictionaryEntry> mockDatabase;

    if (!loadDatasetFromFile("data/kamus_campus.txt", mockDatabase, ownedEggs)) {
        std::cerr << "Dataset gagal dimuat.\n";
        for (EasterEgg* egg : ownedEggs) {
            delete egg;
        }
        ownedEggs.clear();

        ImGui_ImplSDLRenderer2_Shutdown();
        ImGui_ImplSDL2_Shutdown();
        ImGui::DestroyContext();
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    AppState appState;
    bool running = true;

    while (running) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);

            if (event.type == SDL_QUIT) {
                running = false;
            }

            if (event.type == SDL_WINDOWEVENT &&
                event.window.event == SDL_WINDOWEVENT_CLOSE &&
                event.window.windowID == SDL_GetWindowID(window)) {
                running = false;
            }
        }

        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        // Shortcut Global Panic Boss Key
        if (ImGui::IsKeyPressed(ImGuiKey_F1, false)) {
            appState.bossKeyActive = !appState.bossKeyActive;
        }

        if (appState.bossKeyActive && ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
            appState.bossKeyActive = false;
        }

        // Ganti tema dan judul window saat mode berubah
        if (appState.bossKeyActive != appState.prevBossKeyActive) {
            if (appState.bossKeyActive) {
                ThemeHelper::applyExcelBossTheme();
                SDL_SetWindowTitle(
                    window,
                    "Rekap_Praktikum_Struktur_Data_2026.xlsx - Excel"
                );
            } else {
                ThemeHelper::applyCampusTheme();
                SDL_SetWindowTitle(
                    window,
                    "Campus Survival Guide - Kamus Gimmick C++"
                );
            }

            appState.prevBossKeyActive = appState.bossKeyActive;
        }

        if (appState.bossKeyActive) {
            UIRenderer::renderExcelBossMode(appState);
        } else {
            UIRenderer::renderCampusMode(appState, mockDatabase, renderer);
        }

        ImGui::Render();

        SDL_RenderSetScale(
            renderer,
            io.DisplayFramebufferScale.x,
            io.DisplayFramebufferScale.y
        );

        SDL_SetRenderDrawColor(renderer, 250, 244, 230, 255);
        SDL_RenderClear(renderer);

        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);
    }

    // Dealokasi seluruh objek EasterEgg
    for (EasterEgg* egg : ownedEggs) {
        delete egg;
    }
    ownedEggs.clear();

    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}