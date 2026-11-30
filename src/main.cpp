#include <SDL.h>
#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#include "AppModels.hpp"
#include "CampusEggs.hpp"
#include "ThemeHelper.hpp"
#include "UIRenderer.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

// ============================================================================
// INISIALISASI DATASET MOCKUP + OBJEK POLIMORFIK EASTER EGG
// [TODO: INTEGRASI RBT] Nantinya data ini dimuat dari data/kamus_campus.txt
// dan dimasukkan ke rbtIndoToEng & rbtEngToIndo.
// ============================================================================
static std::vector<DictionaryEntry> buildMockDataset(std::vector<EasterEgg*>& ownedEggs) {
    auto registerEgg = [&](EasterEgg* egg) -> EasterEgg* {
        ownedEggs.push_back(egg);
        return egg;
    };

    return {
        {
            "dospem", "thesis advisor",
            "Sosok paling menentukan nasib kelulusan; satu chat singkat darinya bisa menaikkan detak jantung.",
            "\"Bro, dospem baru saja membalas email Bab 2 dengan 47 komentar merah!\"",
            "dospem", "BLACK", 1, registerEgg(new DospemEgg())
        },
        {
            "revisi", "revision",
            "Siklus hidup abadi mahasiswa tingkat akhir yang muncul tepat setelah merasa naskah sudah sempurna.",
            "\"Kirain tinggal ACC, ternyata dapat revisi mayor dari Bab 1.\"",
            "revisi", "RED", 2, registerEgg(new RevisiEgg())
        },
        {
            "titip absen", "proxy attendance",
            "Operasi rahasia berbasis kepercayaan tingkat tinggi saat kelas jam 07.30 pagi.",
            "\"Tolong titip absen ya, aku baru bangun dan motor belum dipanasin.\"",
            "titip_absen", "BLACK", 2, registerEgg(new TitipAbsenEgg())
        },
        {
            "skripsi", "undergraduate thesis",
            "Karya ilmiah pamungkas yang menjadi penentu antara toga wisuda atau bayar UKT semester depan.",
            "\"File Skripsi_Final_V9_FIX_BENERAN.docx masih perlu diedit lagi.\"",
            "skripsi", "RED", 3, registerEgg(new SkripsiEgg())
        },
        {
            "acc", "approval",
            "Tiga huruf sakti berbentuk tanda tangan atau pesan singkat yang melegakan jiwa mahasiswa.",
            "\"Sudah nunggu tiga jam di depan ruang dosen demi satu coretan ACC.\"",
            "acc", "BLACK", 3, registerEgg(new AccRunawayEgg())
        },
        {
            "deadline", "due date",
            "Sumber energi adrenalin terkuat yang sanggup menyelesaikan tugas satu bulan dalam satu malam.",
            "\"Sisa 59 detik sebelum portal pengumpulan Tubes Strukdat ditutup!\"",
            "deadline", "RED", 3, registerEgg(new DeadlineEgg())
        },
        {
            "sks", "credit hours",
            "Secara resmi berarti Satuan Kredit Semester; secara realita berarti Sistem Kebut Semalam.",
            "\"Ambil 24 SKS biar cepat lulus, malah tidur cuma 2 jam per hari.\"",
            "sks", "BLACK", 2, registerEgg(new SksEgg())
        },
        {
            "wisuda", "graduation",
            "Garis finis paling ditunggu setelah melewati ratusan praktikum, kuis dadakan, dan revisi.",
            "\"Akhirnya pakai toga wisuda dan bebas dari pertanyaan kapan lulus!\"",
            "wisuda", "RED", 3, registerEgg(new WisudaEgg())
        }
    };
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        std::cerr << "Error SDL_Init: " << SDL_GetError() << "\n";
        return -1;
    }

    SDL_WindowFlags windowFlags = static_cast<SDL_WindowFlags>(
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
    );

    SDL_Window* window = SDL_CreateWindow(
        "Campus Survival Guide - Kamus Gimmick C++",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1080, 700, windowFlags
    );
    if (window == nullptr) {
        std::cerr << "Error SDL_CreateWindow: " << SDL_GetError() << "\n";
        SDL_Quit();
        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED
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

    // Manajemen kepemilikan objek EasterEgg secara terpusat (anti double-free & memory leak)
    std::vector<EasterEgg*> ownedEggs;
    std::vector<DictionaryEntry> mockDatabase = buildMockDataset(ownedEggs);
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

        // Ganti tema & judul window hanya saat mode berubah
        if (appState.bossKeyActive != appState.prevBossKeyActive) {
            if (appState.bossKeyActive) {
                ThemeHelper::applyExcelBossTheme();
                SDL_SetWindowTitle(window, "Rekap_Praktikum_Struktur_Data_2026.xlsx - Excel");
            } else {
                ThemeHelper::applyCampusTheme();
                SDL_SetWindowTitle(window, "Campus Survival Guide - Kamus Gimmick C++");
            }
            appState.prevBossKeyActive = appState.bossKeyActive;
        }

        if (appState.bossKeyActive) {
            UIRenderer::renderExcelBossMode(appState);
        } else {
            UIRenderer::renderCampusMode(appState, mockDatabase, renderer);
        }

        ImGui::Render();
        SDL_RenderSetScale(renderer, io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);
        SDL_SetRenderDrawColor(renderer, 250, 244, 230, 255);
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);
    }

    // Dealokasi seluruh objek EasterEgg agar tidak terjadi memory leak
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