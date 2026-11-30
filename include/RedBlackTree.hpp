#pragma once

#include <string>
#include "EasterEgg.hpp"

/**
 * ============================================================================
 * SKELETON RED-BLACK TREE (UNTUK KELOMPOK JALUR RBT)
 * ============================================================================
 * Mahasiswa WAJIB mengimplementasikan seluruh algoritma RBT sendiri dari nol:
 * 1. Struct/Class Node (key, translation, pointer EasterEgg, color RED/BLACK, parent, left, right)
 * 2. Operasi Rotasi Kiri (Left Rotation) & Rotasi Kanan (Right Rotation)
 * 3. Prosedur Penyeimbangan Insert (Insert Fix-Up) untuk mematuhi 5 aturan RBT
 * 4. Algoritma Pencarian (Search) dengan efisiensi O(log N)
 * 5. Destruktor untuk membersihkan seluruh node dari memori (delete)
 *
 * DILARANG MENGGUNAKAN std::map / std::set DARI STL!
 */
class RedBlackTree {
private:
    // TODO: Definisikan Node pointer root dan variabel pendukung lainnya di sini

public:
    RedBlackTree() {
        // TODO: Inisialisasi tree kosong
    }

    ~RedBlackTree() {
        // TODO: Bersihkan seluruh node dengan rekursif / post-order traversal
    }

    // TODO: Sisipkan kata, terjemahan, dan pointer gimmick ke dalam RBT
    bool insert(const std::string& key, const std::string& translation, EasterEgg* gimmick = nullptr) {
        // [TUGAS MAHASISWA]: Implementasikan logika BST Insert + RBT Balancing
        (void)key; (void)translation; (void)gimmick;
        return false;
    }

    // TODO: Cari kata pada RBT
    bool search(const std::string& key, std::string& outTranslation, EasterEgg*& outGimmick) {
        // [TUGAS MAHASISWA]: Implementasikan pencarian O(log N)
        (void)key; (void)outTranslation; (void)outGimmick;
        return false;
    }
};
