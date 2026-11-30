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
#include "RedBlackTree.hpp"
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

// Membaca dataset dari data/kamus_campus.txt (format 5 kolom dipisah '|')
// lalu memasukkannya langsung ke 2 pohon Red-Black Tree:
//   - rbtIndoToEng (key = Indonesia, translation = English)
//   - rbtEngToIndo (key = English,   translation = Indonesia)
static bool loadDatasetFromFile(
    const std::string& path,
    RedBlackTree& rbtIndoToEng,
    RedBlackTree& rbtEngToIndo,
    std::vector<QuickPickItem>& quickPicks,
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

        std::string trimmedLine = StringUtil::trim(line);
        if (trimmedLine.empty() || trimmedLine[0] == '#') {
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

        const std::string& indo            = fields[0];
        const std::string& eng             = fields[1];
        const std::string& campusNote      = fields[2];
        const std::string& exampleSentence = fields[3];
        const std::string& gimmickTag      = fields[4];

        EasterEgg* egg = createGimmick(gimmickTag);
        if (egg != nullptr) {
            ownedEggs.push_back(egg);
        } else if (!gimmickTag.empty()) {
            std::cerr << "Gimmick tidak dikenali pada baris "
                      << lineNumber << ": " << gimmickTag << '\n';
        }

        // Masukkan ke 2 pohon RBT (pointer EasterEgg* dipakai bersama, dimiliki ownedEggs)
        bool insertedIndo = rbtIndoToEng.insert(
            indo, eng, campusNote, exampleSentence, gimmickTag, egg
        );
        rbtEngToIndo.insert(
            eng, indo, campusNote, exampleSentence, gimmickTag, egg
        );

        if (insertedIndo) {
            quickPicks.push_back({indo, eng});
        }
    }

    std::cout << "Berhasil memuat " << rbtIndoToEng.size()
              << " entri dari " << path << '\n';
    std::cout << "[RBT ID->EN] size=" << rbtIndoToEng.size()
              << ", height=" << rbtIndoToEng.height()
              << ", valid=" << (rbtIndoToEng.verify() ? "OK" : "INVALID") << '\n';
    std::cout << "[RBT EN->ID] size=" << rbtEngToIndo.size()
              << ", height=" << rbtEngToIndo.height()
              << ", valid=" << (rbtEngToIndo.verify() ? "OK" : "INVALID") << '\n';

    return !rbtIndoToEng.empty();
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
        std::cerr << "Error SDL_CreateWindow: "
                  << SDL_GetError() << "\n";

        SDL_Quit();
        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED
    );

    if (renderer == nullptr) {
        renderer = SDL_CreateRenderer(
            window,
            -1,
            SDL_RENDERER_SOFTWARE
        );
    }

    if (renderer == nullptr) {
        std::cerr << "Error SDL_CreateRenderer: "
                  << SDL_GetError() << "\n";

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

    // Dua pohon Red-Black Tree + pemilik memori EasterEgg + label quick-pick
    RedBlackTree rbtIndoToEng;
    RedBlackTree rbtEngToIndo;
    std::vector<QuickPickItem> quickPicks;
    std::vector<EasterEgg*> ownedEggs;

    if (!loadDatasetFromFile(
            "data/kamus_campus.txt",
            rbtIndoToEng,
            rbtEngToIndo,
            quickPicks,
            ownedEggs)) {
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

        if (appState.bossKeyActive &&
            ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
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
            UIRenderer::renderCampusMode(
                appState,
                rbtIndoToEng,
                rbtEngToIndo,
                quickPicks,
                renderer
            );
        }

        ImGui::Render();

        SDL_RenderSetScale(
            renderer,
            io.DisplayFramebufferScale.x,
            io.DisplayFramebufferScale.y
        );

        SDL_SetRenderDrawColor(renderer, 250, 244, 230, 255);
        SDL_RenderClear(renderer);

        ImGui_ImplSDLRenderer2_RenderDrawData(
            ImGui::GetDrawData(),
            renderer
        );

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