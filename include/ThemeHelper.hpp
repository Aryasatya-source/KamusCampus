#pragma once

#include "../libs/imgui/imgui.h"

/**
 * ============================================================================
 * THEME HELPER: PRESET WARNA & STYLING SESUAI TEMA KELOMPOK
 * ============================================================================
 * Tema Aktif Kelompok 5: Campus Survival Guide & Panic Boss Key (Excel Mode)
 */
class ThemeHelper {
public:
    // ========================================================================
    // TEMA 5: CAMPUS SURVIVAL GUIDE (Kertas Binder & Sticky Notes)
    // ========================================================================
    static void applyCampusTheme() {
        ImGui::StyleColorsLight();
        ImGuiStyle& style = ImGui::GetStyle();

        // Bentuk & Spasi
        style.WindowRounding    = 0.0f;
        style.ChildRounding     = 8.0f;
        style.FrameRounding     = 6.0f;
        style.PopupRounding     = 6.0f;
        style.ScrollbarRounding = 6.0f;
        style.GrabRounding      = 6.0f;
        style.TabRounding       = 6.0f;

        style.WindowBorderSize  = 0.0f;
        style.ChildBorderSize   = 1.5f;
        style.FrameBorderSize   = 1.0f;

        style.WindowPadding     = ImVec2(24.0f, 18.0f);
        style.FramePadding      = ImVec2(10.0f, 7.0f);
        style.ItemSpacing       = ImVec2(10.0f, 8.0f);
        style.ScrollbarSize     = 12.0f;

        ImVec4* colors = style.Colors;
        // Kertas Binder Krem Hangat (#FAF4E6) & Teks Tinta Pulpen (#1E293B)
        colors[ImGuiCol_WindowBg]            = ImVec4(0.980f, 0.957f, 0.902f, 1.00f);
        colors[ImGuiCol_ChildBg]             = ImVec4(1.000f, 0.992f, 0.969f, 0.96f);
        colors[ImGuiCol_PopupBg]             = ImVec4(1.000f, 0.996f, 0.980f, 0.98f);
        colors[ImGuiCol_Text]                = ImVec4(0.118f, 0.161f, 0.231f, 1.00f);
        colors[ImGuiCol_TextDisabled]        = ImVec4(0.420f, 0.467f, 0.533f, 1.00f);

        // Border bernuansa kertas & kayu
        colors[ImGuiCol_Border]              = ImVec4(0.780f, 0.720f, 0.610f, 0.90f);
        colors[ImGuiCol_BorderShadow]        = ImVec4(0.000f, 0.000f, 0.000f, 0.00f);
        colors[ImGuiCol_Separator]           = ImVec4(0.800f, 0.745f, 0.650f, 0.85f);

        // Input Box (Putih Kertas Bersih)
        colors[ImGuiCol_FrameBg]             = ImVec4(1.000f, 1.000f, 1.000f, 1.00f);
        colors[ImGuiCol_FrameBgHovered]      = ImVec4(0.955f, 0.976f, 1.000f, 1.00f);
        colors[ImGuiCol_FrameBgActive]       = ImVec4(0.910f, 0.945f, 1.000f, 1.00f);

        // Tombol Default (Biru Pastel Stabilo agar teks gelap tetap kontras)
        colors[ImGuiCol_Button]              = ImVec4(0.863f, 0.918f, 0.996f, 1.00f);
        colors[ImGuiCol_ButtonHovered]       = ImVec4(0.749f, 0.859f, 0.996f, 1.00f);
        colors[ImGuiCol_ButtonActive]        = ImVec4(0.576f, 0.773f, 0.992f, 1.00f);

        // Header / Selectable
        colors[ImGuiCol_Header]              = ImVec4(0.863f, 0.918f, 0.996f, 0.85f);
        colors[ImGuiCol_HeaderHovered]       = ImVec4(0.749f, 0.859f, 0.996f, 1.00f);
        colors[ImGuiCol_HeaderActive]        = ImVec4(0.576f, 0.773f, 0.992f, 1.00f);

        // Scrollbar & Highlight
        colors[ImGuiCol_ScrollbarBg]         = ImVec4(0.945f, 0.918f, 0.855f, 0.70f);
        colors[ImGuiCol_ScrollbarGrab]       = ImVec4(0.740f, 0.680f, 0.580f, 0.90f);
        colors[ImGuiCol_ScrollbarGrabHovered]= ImVec4(0.620f, 0.560f, 0.460f, 1.00f);
        colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.500f, 0.440f, 0.350f, 1.00f);
        colors[ImGuiCol_CheckMark]           = ImVec4(0.145f, 0.388f, 0.922f, 1.00f);
        colors[ImGuiCol_TextSelectedBg]      = ImVec4(0.992f, 0.878f, 0.278f, 0.65f);
    }

    // ========================================================================
    // MODE BOSS KEY: KAMUFLASE SPREADSHEET EXCEL (#217346)
    // ========================================================================
    static void applyExcelBossTheme() {
        ImGui::StyleColorsLight();
        ImGuiStyle& style = ImGui::GetStyle();

        style.WindowRounding    = 0.0f;
        style.ChildRounding     = 0.0f;
        style.FrameRounding     = 0.0f;
        style.PopupRounding     = 0.0f;
        style.ScrollbarRounding = 0.0f;
        style.GrabRounding      = 0.0f;

        style.WindowBorderSize  = 0.0f;
        style.ChildBorderSize   = 1.0f;
        style.FrameBorderSize   = 1.0f;

        style.WindowPadding     = ImVec2(0.0f, 0.0f);
        style.FramePadding      = ImVec2(8.0f, 5.0f);
        style.ItemSpacing       = ImVec2(6.0f, 4.0f);
        style.CellPadding       = ImVec2(8.0f, 5.0f);

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_WindowBg]            = ImVec4(1.000f, 1.000f, 1.000f, 1.00f);
        colors[ImGuiCol_ChildBg]             = ImVec4(1.000f, 1.000f, 1.000f, 1.00f);
        colors[ImGuiCol_Text]                = ImVec4(0.110f, 0.110f, 0.110f, 1.00f);
        colors[ImGuiCol_TextDisabled]        = ImVec4(0.450f, 0.450f, 0.450f, 1.00f);
        colors[ImGuiCol_Border]              = ImVec4(0.810f, 0.810f, 0.810f, 1.00f);
        colors[ImGuiCol_Separator]           = ImVec4(0.830f, 0.830f, 0.830f, 1.00f);
        colors[ImGuiCol_FrameBg]             = ImVec4(1.000f, 1.000f, 1.000f, 1.00f);

        colors[ImGuiCol_Button]              = ImVec4(0.940f, 0.940f, 0.940f, 1.00f);
        colors[ImGuiCol_ButtonHovered]       = ImVec4(0.855f, 0.925f, 0.886f, 1.00f);
        colors[ImGuiCol_ButtonActive]        = ImVec4(0.750f, 0.875f, 0.805f, 1.00f);

        colors[ImGuiCol_Header]              = ImVec4(0.129f, 0.451f, 0.275f, 0.18f);
        colors[ImGuiCol_HeaderHovered]       = ImVec4(0.129f, 0.451f, 0.275f, 0.28f);
        colors[ImGuiCol_HeaderActive]        = ImVec4(0.129f, 0.451f, 0.275f, 0.40f);

        colors[ImGuiCol_TableHeaderBg]       = ImVec4(0.925f, 0.935f, 0.925f, 1.00f);
        colors[ImGuiCol_TableBorderStrong]   = ImVec4(0.740f, 0.740f, 0.740f, 1.00f);
        colors[ImGuiCol_TableBorderLight]    = ImVec4(0.855f, 0.855f, 0.855f, 1.00f);
        colors[ImGuiCol_TableRowBg]          = ImVec4(1.000f, 1.000f, 1.000f, 1.00f);
        colors[ImGuiCol_TableRowBgAlt]       = ImVec4(0.975f, 0.985f, 0.978f, 1.00f);
    }

    // ========================================================================
    // PRESET BAWAAN TEMPLATE
    // ========================================================================
    static void applyProgrammerTheme() {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 0.0f;
        style.FrameRounding = 0.0f;
        style.FrameBorderSize = 1.0f;

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_WindowBg]       = ImVec4(0.02f, 0.04f, 0.02f, 1.00f);
        colors[ImGuiCol_Text]           = ImVec4(0.00f, 1.00f, 0.20f, 1.00f);
        colors[ImGuiCol_Border]         = ImVec4(0.00f, 0.80f, 0.20f, 0.80f);
        colors[ImGuiCol_FrameBg]        = ImVec4(0.05f, 0.10f, 0.05f, 1.00f);
        colors[ImGuiCol_Button]         = ImVec4(0.00f, 0.40f, 0.10f, 1.00f);
        colors[ImGuiCol_ButtonHovered]  = ImVec4(0.00f, 0.70f, 0.20f, 1.00f);
        colors[ImGuiCol_ButtonActive]   = ImVec4(0.00f, 1.00f, 0.30f, 1.00f);
        colors[ImGuiCol_CheckMark]      = ImVec4(0.00f, 1.00f, 0.20f, 1.00f);
    }

    static void applyGamerTheme() {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 4.0f;
        style.FrameRounding = 3.0f;

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_WindowBg]       = ImVec4(0.08f, 0.04f, 0.15f, 1.00f);
        colors[ImGuiCol_Text]           = ImVec4(0.00f, 0.95f, 1.00f, 1.00f);
        colors[ImGuiCol_Border]         = ImVec4(1.00f, 0.00f, 0.50f, 0.80f);
        colors[ImGuiCol_FrameBg]        = ImVec4(0.15f, 0.08f, 0.25f, 1.00f);
        colors[ImGuiCol_Button]         = ImVec4(0.80f, 0.00f, 0.45f, 1.00f);
        colors[ImGuiCol_ButtonHovered]  = ImVec4(0.90f, 0.10f, 0.60f, 1.00f);
        colors[ImGuiCol_ButtonActive]   = ImVec4(0.00f, 0.95f, 1.00f, 1.00f);
        colors[ImGuiCol_CheckMark]      = ImVec4(1.00f, 0.90f, 0.00f, 1.00f);
    }

    static void applyJakselTheme() {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 12.0f;
        style.FrameRounding = 8.0f;

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_WindowBg]       = ImVec4(0.96f, 0.94f, 0.92f, 1.00f);
        colors[ImGuiCol_Text]           = ImVec4(0.20f, 0.18f, 0.18f, 1.00f);
        colors[ImGuiCol_Border]         = ImVec4(0.85f, 0.75f, 0.70f, 0.80f);
        colors[ImGuiCol_FrameBg]        = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
        colors[ImGuiCol_Button]         = ImVec4(0.82f, 0.65f, 0.60f, 1.00f);
        colors[ImGuiCol_ButtonHovered]  = ImVec4(0.90f, 0.72f, 0.68f, 1.00f);
        colors[ImGuiCol_ButtonActive]   = ImVec4(0.75f, 0.58f, 0.52f, 1.00f);
        colors[ImGuiCol_CheckMark]      = ImVec4(0.60f, 0.40f, 0.35f, 1.00f);
    }

    static void applyCryptoTheme() {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 6.0f;
        style.FrameRounding = 4.0f;

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_WindowBg]       = ImVec4(0.07f, 0.09f, 0.12f, 1.00f);
        colors[ImGuiCol_Text]           = ImVec4(0.93f, 0.94f, 0.96f, 1.00f);
        colors[ImGuiCol_Border]         = ImVec4(0.18f, 0.22f, 0.28f, 1.00f);
        colors[ImGuiCol_FrameBg]        = ImVec4(0.12f, 0.15f, 0.20f, 1.00f);
        colors[ImGuiCol_Button]         = ImVec4(0.05f, 0.65f, 0.40f, 1.00f);
        colors[ImGuiCol_ButtonHovered]  = ImVec4(0.08f, 0.80f, 0.50f, 1.00f);
        colors[ImGuiCol_ButtonActive]   = ImVec4(0.85f, 0.20f, 0.25f, 1.00f);
        colors[ImGuiCol_CheckMark]      = ImVec4(0.05f, 0.75f, 0.45f, 1.00f);
    }
};