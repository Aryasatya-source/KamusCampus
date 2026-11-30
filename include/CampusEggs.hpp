#pragma once

#include <string>
#include "../libs/stb_image.h"
#include <SDL.h>
#include "EasterEgg.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>
#include <cstdint>

// 1. Dospem
class DospemEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        ImDrawList* dl = ImGui::GetWindowDrawList();
        float t = static_cast<float>(ImGui::GetTime());
        float pulse = 0.5f + 0.5f * std::sin(t * 7.5f);

        ImVec2 pMin = ImGui::GetCursorScreenPos();
        ImVec2 avail = ImGui::GetContentRegionAvail();
        ImVec2 pMax(pMin.x + avail.x, pMin.y + 84.0f);

        ImU32 bgCol = ImGui::ColorConvertFloat4ToU32(
            ImVec4(0.86f, 0.15f, 0.15f, 0.12f + 0.20f * pulse)
        );
        ImU32 borderCol = ImGui::ColorConvertFloat4ToU32(
            ImVec4(0.86f, 0.15f, 0.15f, 0.55f + 0.45f * pulse)
        );

        dl->AddRectFilled(pMin, pMax, bgCol, 8.0f);
        dl->AddRect(pMin, pMax, borderCol, 8.0f, 2.5f);

        ImGui::SetCursorScreenPos(ImVec2(pMin.x + 16.0f, pMin.y + 14.0f));
        ImGui::PushFont(ImGui::GetFont(), 22.0f);
        ImGui::TextColored(
            ImVec4(0.80f, 0.10f, 0.10f, 1.0f),
            "PERINGATAN DARURAT!"
        );
        ImGui::PopFont();

        int dots = static_cast<int>(t * 3.0f) % 4;
        std::string typingStr = "Dospem sedang mengetik";
        typingStr.append(static_cast<size_t>(dots), '.');

        ImGui::SetCursorScreenPos(ImVec2(pMin.x + 16.0f, pMin.y + 46.0f));
        ImGui::TextColored(
            ImVec4(0.45f, 0.08f, 0.08f, 1.0f),
            "%s",
            typingStr.c_str()
        );

        ImGui::SetCursorScreenPos(ImVec2(pMin.x, pMax.y + 16.0f));
        ImGui::TextWrapped("Pesan Masuk (06:58 WITA):");
        ImGui::Spacing();

        ImGui::PushStyleColor(
            ImGuiCol_ChildBg,
            ImVec4(0.92f, 0.98f, 0.91f, 1.0f)
        );

        ImGui::BeginChild(
            "##chat_bubble",
            ImVec2(0.0f, 88.0f),
            ImGuiChildFlags_Borders
        );

        ImGui::TextWrapped(
            "\"Mas/Mbak, Bab 1 sampai Bab 3 masih kurang sinkron. "
            "Temui saya di ruangan jam 07.30 bawa print-out baru ya.\""
        );

        ImGui::TextColored(
            ImVec4(0.40f, 0.50f, 0.40f, 1.0f),
            "Read 06:59  |  [Slot Audio Horor .wav]"
        );

        ImGui::EndChild();
        ImGui::PopStyleColor();
    }
};

// 2. Revisi
class RevisiEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;
        ImDrawList* dl = ImGui::GetWindowDrawList();
        float t = static_cast<float>(ImGui::GetTime());

        float shakeX = std::sin(t * 48.0f) * 5.0f;
        float shakeY = std::cos(t * 53.0f) * 3.5f;

        ImVec2 basePos = ImGui::GetCursorScreenPos();
        ImVec2 stampMin(
            basePos.x + 18.0f + shakeX,
            basePos.y + 18.0f + shakeY
        );
        ImVec2 stampMax(stampMin.x + 340.0f, stampMin.y + 78.0f);

        dl->AddRectFilled(
            stampMin,
            stampMax,
            IM_COL32(254, 226, 226, 220),
            6.0f
        );

        dl->AddRect(
            stampMin,
            stampMax,
            IM_COL32(220, 38, 38, 255),
            6.0f,
            3.5f
        );

        ImGui::SetCursorScreenPos(
            ImVec2(stampMin.x + 20.0f, stampMin.y + 22.0f)
        );

        ImGui::PushFont(ImGui::GetFont(), 24.0f);
        ImGui::TextColored(
            ImVec4(0.863f, 0.149f, 0.149f, 1.0f),
            "CORET & ULANGI BAB 1!"
        );
        ImGui::PopFont();

        ImGui::SetCursorScreenPos(
            ImVec2(basePos.x, basePos.y + 120.0f)
        );

        ImGui::TextColored(
            ImVec4(0.75f, 0.15f, 0.15f, 1.0f),
            "Catatan Tinta Merah:"
        );

        ImGui::BulletText("Spasi paragraf ke-3 meleset 0.2 cm");
        ImGui::BulletText("Daftar pustaka belum pakai format terbaru");
        ImGui::BulletText("Coba tambah 15 jurnal internasional lagi ya");
    }
};

// 3. ACC
class AccRunawayEgg : public EasterEgg {
private:
    float btnOffsetX = 60.0f;
    float btnOffsetY = 55.0f;
    int escapeCount = 0;

public:
    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;

        ImGui::TextWrapped(
            "Coba klik tombol di bawah ini untuk mendapatkan tanda tangan ACC hari ini:"
        );

        ImGui::Spacing();

        ImVec2 areaAvail = ImGui::GetContentRegionAvail();
        float boxH = std::max(150.0f, areaAvail.y - 45.0f);

        ImGui::PushStyleColor(
            ImGuiCol_ChildBg,
            ImVec4(0.97f, 0.97f, 0.99f, 1.0f)
        );

        ImGui::BeginChild(
            "##acc_playground",
            ImVec2(0.0f, boxH),
            ImGuiChildFlags_Borders
        );

        {
            ImVec2 playSize = ImGui::GetContentRegionAvail();

            const float btnW = 190.0f;
            const float btnH = 38.0f;

            float maxX = std::max(10.0f, playSize.x - btnW - 16.0f);
            float maxY = std::max(10.0f, playSize.y - btnH - 16.0f);

            ImGui::SetCursorPos(ImVec2(
                std::min(btnOffsetX, maxX),
                std::min(btnOffsetY, maxY)
            ));

            ImGui::PushStyleColor(
                ImGuiCol_Button,
                ImVec4(0.086f, 0.639f, 0.290f, 1.0f)
            );

            ImGui::PushStyleColor(
                ImGuiCol_ButtonHovered,
                ImVec4(0.133f, 0.773f, 0.369f, 1.0f)
            );

            ImGui::PushStyleColor(
                ImGuiCol_Text,
                ImVec4(1.0f, 1.0f, 1.0f, 1.0f)
            );

            ImGui::Button(
                "Minta TTD / ACC Dospem",
                ImVec2(btnW, btnH)
            );

            ImGui::PopStyleColor(3);

            if (ImGui::IsItemHovered()) {
                escapeCount++;

                int rx = std::rand() % static_cast<int>(maxX + 1.0f);
                int ry = std::rand() % static_cast<int>(maxY + 1.0f);

                btnOffsetX = 8.0f + static_cast<float>(rx);
                btnOffsetY = 8.0f + static_cast<float>(ry);
            }
        }

        ImGui::EndChild();
        ImGui::PopStyleColor();

        ImGui::Spacing();

        ImGui::TextColored(
            ImVec4(0.80f, 0.20f, 0.20f, 1.0f),
            "Status: Dospem sedang keluar kota / rapat (%d kali gagal dikejar)",
            escapeCount
        );
    }
};

// 4. Titip Absen
class TitipAbsenEgg : public EasterEgg {
private:
    bool confirmed = false;

public:
    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;

        ImDrawList* dl = ImGui::GetWindowDrawList();

        ImVec2 pMin = ImGui::GetCursorScreenPos();
        ImVec2 avail = ImGui::GetContentRegionAvail();

        float cardW = std::min(avail.x, 380.0f);
        ImVec2 pMax(pMin.x + cardW, pMin.y + 145.0f);

        dl->AddRectFilled(
            pMin,
            pMax,
            IM_COL32(255, 255, 255, 255),
            4.0f
        );

        dl->AddRect(
            pMin,
            pMax,
            IM_COL32(180, 175, 165, 255),
            4.0f,
            1.5f
        );

        dl->AddRectFilled(
            ImVec2(pMin.x + 12.0f, pMin.y + 12.0f),
            ImVec2(pMax.x - 12.0f, pMax.y - 42.0f),
            IM_COL32(30, 41, 59, 255),
            3.0f
        );

        ImGui::SetCursorScreenPos(
            ImVec2(pMin.x + 24.0f, pMin.y + 32.0f)
        );

        ImGui::PushFont(ImGui::GetFont(), 18.0f);

        ImGui::TextColored(
            ImVec4(1.0f, 0.95f, 0.58f, 1.0f),
            "[ SLOT GAMBAR MEME PNG ]"
        );

        ImGui::PopFont();

        ImGui::SetCursorScreenPos(
            ImVec2(pMin.x + 24.0f, pMin.y + 62.0f)
        );

        ImGui::TextColored(
            ImVec4(0.85f, 0.90f, 0.98f, 1.0f),
            "assets/meme_titip_absen.png (stb_image)"
        );

        ImGui::SetCursorScreenPos(
            ImVec2(pMin.x + 14.0f, pMax.y - 32.0f)
        );

        ImGui::TextColored(
            ImVec4(0.20f, 0.25f, 0.33f, 1.0f),
            "\"Teman Sejati di Kelas 07.30 Pagi\""
        );

        ImGui::SetCursorScreenPos(
            ImVec2(pMin.x, pMax.y + 14.0f)
        );

        ImGui::Checkbox(
            "Konfirmasi: Dosen belum cek tanda tangan palsu",
            &confirmed
        );

        if (confirmed) {
            ImGui::TextColored(
                ImVec4(0.09f, 0.55f, 0.25f, 1.0f),
                "Aman! Kehadiran tercatat 100%%."
            );
        }
    }
};

// 5. Skripsi
class SkripsiEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;

        float t = static_cast<float>(ImGui::GetTime());
        float progress = 0.85f + 0.14f * std::sin(t * 2.5f);

        ImGui::PushFont(ImGui::GetFont(), 19.0f);

        ImGui::TextColored(
            ImVec4(0.145f, 0.388f, 0.922f, 1.0f),
            "Status Kelulusan Mahasiswa:"
        );

        ImGui::PopFont();
        ImGui::Spacing();

        ImGui::ProgressBar(
            progress,
            ImVec2(-1.0f, 28.0f),
            "Menunggu Revisi Final_V14..."
        );

        ImGui::Spacing();

        ImGui::TextWrapped(
            "Error: Skripsi_FIX_BENERAN.docx tidak dapat ditutup "
            "sebelum dospem berkata 'Lanjut Semhas'."
        );
    }
};

// 6. Deadline
class DeadlineEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;

        float t = static_cast<float>(ImGui::GetTime());
        float shake = std::sin(t * 60.0f) * 3.0f;

        int secLeft = 59 - (static_cast<int>(t) % 60);
        int msLeft = 99 - (static_cast<int>(t * 100.0f) % 100);

        ImGui::SetCursorPosX(
            ImGui::GetCursorPosX() + shake
        );

        ImGui::PushFont(ImGui::GetFont(), 32.0f);

        ImGui::TextColored(
            ImVec4(0.863f, 0.149f, 0.149f, 1.0f),
            "00 : %02d : %02d",
            secLeft,
            msLeft
        );

        ImGui::PopFont();
        ImGui::Spacing();

        ImGui::TextColored(
            ImVec4(0.75f, 0.15f, 0.15f, 1.0f),
            "MODE PANIK: Portal pengumpulan segera dikunci!"
        );

        ImGui::ProgressBar(
            static_cast<float>(secLeft) / 59.0f,
            ImVec2(-1.0f, 20.0f)
        );
    }
};

// 7. SKS
class SksEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;

        float t = static_cast<float>(ImGui::GetTime());
        float energy = 0.05f + 0.08f * (
            0.5f + 0.5f * std::sin(t * 4.0f)
        );

        ImGui::PushFont(ImGui::GetFont(), 20.0f);

        ImGui::TextColored(
            ImVec4(0.85f, 0.45f, 0.05f, 1.0f),
            "SISTEM KEBUT SEMALAM AKTIF"
        );

        ImGui::PopFont();
        ImGui::Spacing();

        ImGui::Text("Energi Tubuh:");

        ImGui::ProgressBar(
            energy,
            ImVec2(-1.0f, 22.0f),
            "3% - Kritis"
        );

        ImGui::Spacing();
        ImGui::Text("Kadar Kafein Darah:");

        ImGui::ProgressBar(
            0.96f,
            ImVec2(-1.0f, 22.0f),
            "96% - Kopi Sachet x4"
        );
    }
};

// 8. Wisuda
class WisudaEgg : public EasterEgg {
public:
    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;

        ImDrawList* dl = ImGui::GetWindowDrawList();
        float t = static_cast<float>(ImGui::GetTime());

        ImVec2 pMin = ImGui::GetCursorScreenPos();
        ImVec2 avail = ImGui::GetContentRegionAvail();

        float h = std::max(170.0f, avail.y - 10.0f);
        ImVec2 pMax(pMin.x + avail.x, pMin.y + h);

        dl->AddRectFilled(
            pMin,
            pMax,
            IM_COL32(239, 246, 255, 255),
            8.0f
        );

        dl->AddRect(
            pMin,
            pMax,
            IM_COL32(37, 99, 235, 180),
            8.0f,
            1.5f
        );

        const ImU32 confettiColors[5] = {
            IM_COL32(239, 68, 68, 230),
            IM_COL32(37, 99, 235, 230),
            IM_COL32(234, 179, 8, 230),
            IM_COL32(34, 197, 94, 230),
            IM_COL32(168, 85, 247, 230)
        };

        for (int i = 0; i < 28; ++i) {
            float fx = std::fmod(
                static_cast<float>(i * 53) +
                std::sin(t * 2.0f + static_cast<float>(i)) * 18.0f,
                std::max(40.0f, avail.x - 16.0f)
            );

            if (fx < 0.0f) {
                fx += avail.x - 16.0f;
            }

            float speed = 35.0f + static_cast<float>((i % 5) * 14);

            float fy = std::fmod(
                t * speed + static_cast<float>(i * 29),
                std::max(40.0f, h - 16.0f)
            );

            ImVec2 cPos(
                pMin.x + 8.0f + fx,
                pMin.y + 8.0f + fy
            );

            dl->AddRectFilled(
                cPos,
                ImVec2(cPos.x + 8.0f, cPos.y + 6.0f),
                confettiColors[i % 5],
                1.0f
            );
        }

        ImGui::SetCursorScreenPos(
            ImVec2(pMin.x + 22.0f, pMin.y + h * 0.36f)
        );

        ImGui::PushFont(ImGui::GetFont(), 24.0f);

        ImGui::TextColored(
            ImVec4(0.118f, 0.251f, 0.686f, 1.0f),
            "SELAMAT WISUDA! S.Kom"
        );

        ImGui::PopFont();

        ImGui::SetCursorScreenPos(
            ImVec2(pMin.x + 22.0f, pMin.y + h * 0.36f + 34.0f)
        );

        ImGui::TextColored(
            ImVec4(0.20f, 0.30f, 0.45f, 1.0f),
            "Misi Bertahan Hidup di Kampus: SELESAI!"
        );
    }
};

// 9. Image Meme JPEG
class ImageMemeEgg : public EasterEgg {
private:
    std::string imagePath;
    SDL_Texture* texture = nullptr;
    int imageWidth = 0;
    int imageHeight = 0;
    bool loadAttempted = false;

public:
    explicit ImageMemeEgg(const std::string& path)
    : imagePath(path) {}

    ~ImageMemeEgg() override {
        if (texture != nullptr) {
            SDL_DestroyTexture(texture);
        }
    }

    void renderUI(SDL_Renderer* renderer) override {
        if (!loadAttempted) {
            loadAttempted = true;

            int channels = 0;

            unsigned char* pixels = stbi_load( 
                imagePath.c_str(),
                &imageWidth,
                &imageHeight,
                &channels,
                4
            );

            if (pixels != nullptr) {
                SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormatFrom(
                    pixels,
                    imageWidth,
                    imageHeight,
                    32,
                    imageWidth * 4,
                    SDL_PIXELFORMAT_RGBA32
                );

                if (surface != nullptr) {
                    texture = SDL_CreateTextureFromSurface(
                        renderer,
                        surface
                    );

                    SDL_FreeSurface(surface);
                }

                stbi_image_free(pixels);
            }
        }

        if (texture == nullptr) {
            ImGui::TextColored(
                ImVec4(1.0f, 0.2f, 0.2f, 1.0f),
                "Gagal memuat gambar: %s",
                imagePath.c_str()
            );
            return;
        }

        ImGui::Text("Campus Meme Collection");
        ImGui::Separator();

        const float availableWidth =
            ImGui::GetContentRegionAvail().x;

        const float maxHeight = 350.0f;

        const float scale = std::min(
            availableWidth / static_cast<float>(imageWidth),
            maxHeight / static_cast<float>(imageHeight)
        );

        const ImVec2 displaySize(
            static_cast<float>(imageWidth) * scale,
            static_cast<float>(imageHeight) * scale
        );

        ImGui::Image(
            (ImTextureID)(intptr_t)texture,
            displaySize
        );
    }
};

// ============================================================================
// AUDIO ALERT EASTER EGG
// ============================================================================
class AudioAlertEgg : public EasterEgg {
private:
    std::string audioPath;
    std::string audioName;

    SDL_AudioSpec audioSpec{};
    Uint8* audioBuffer = nullptr;
    Uint32 audioLength = 0;
    SDL_AudioDeviceID audioDevice = 0;

    bool loadAttempted = false;
    std::string status = "Tekan tombol untuk memutar audio.";

    bool loadAudio() {
        if (loadAttempted) {
            return audioBuffer != nullptr;
        }

        loadAttempted = true;

        if (SDL_LoadWAV(
                audioPath.c_str(),
                &audioSpec,
                &audioBuffer,
                &audioLength
            ) == nullptr) {
            status = std::string("Gagal memuat audio: ") + SDL_GetError();
            return false;
        }

        audioDevice = SDL_OpenAudioDevice(
            nullptr,
            0,
            &audioSpec,
            nullptr,
            0
        );

        if (audioDevice == 0) {
            status = std::string("Gagal membuka audio: ") + SDL_GetError();
            SDL_FreeWAV(audioBuffer);
            audioBuffer = nullptr;
            audioLength = 0;
            return false;
        }

        return true;
    }

public:
    AudioAlertEgg(const std::string& path, const std::string& name)
        : audioPath(path), audioName(name) {}

    ~AudioAlertEgg() override {
        if (audioDevice != 0) {
            SDL_ClearQueuedAudio(audioDevice);
            SDL_CloseAudioDevice(audioDevice);
        }

        if (audioBuffer != nullptr) {
            SDL_FreeWAV(audioBuffer);
        }
    }

    void renderUI(SDL_Renderer* renderer) override {
        (void)renderer;

        ImGui::Separator();
        ImGui::Text("AUDIO ALERT: %s", audioName.c_str());

        if (ImGui::Button(
                ("Putar Audio##" + audioName).c_str()
            )) {
            if (loadAudio()) {
                SDL_ClearQueuedAudio(audioDevice);

                if (SDL_QueueAudio(
                        audioDevice,
                        audioBuffer,
                        audioLength
                    ) == 0) {
                    SDL_PauseAudioDevice(audioDevice, 0);
                    status = "Audio sedang diputar!";
                } else {
                    status = std::string("Gagal memutar audio: ")
                             + SDL_GetError();
                }
            }
        }

        ImGui::SameLine();

        if (ImGui::Button(
                ("Stop##" + audioName).c_str()
            )) {
            if (audioDevice != 0) {
                SDL_ClearQueuedAudio(audioDevice);
                status = "Audio dihentikan.";
            }
        }

        ImGui::TextWrapped("%s", status.c_str());
        ImGui::Separator();
    }
};