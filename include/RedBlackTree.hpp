#pragma once
// ============================================================================
//  RedBlackTree.hpp
//  Red-Black Tree mandiri (from scratch) - TANPA std::map/unordered_map/set.
//  Dipakai untuk kamus Indonesia <-> English (key dibandingkan case-insensitive).
// ============================================================================
#include <cstddef>
#include <string>
#include <vector>

class EasterEgg;  // forward declaration (didefinisikan di EasterEgg.hpp)

enum class NodeColor { RED, BLACK };

class RedBlackTree {
public:
    // ------------------------------------------------------------------
    //  Node
    // ------------------------------------------------------------------
    struct Node {
        std::string key;              // kata kunci (bentuk asli, mis. "Titip Absen")
        std::string translation;      // terjemahan
        std::string campusNote;       // catatan kampus
        std::string exampleSentence;  // contoh kalimat
        std::string gimmickTag;       // tag easter egg, mis. "dospem" / "" jika tidak ada
        EasterEgg*  egg;              // pointer ke easter egg (boleh nullptr)
        NodeColor   color;
        Node*       left;
        Node*       right;
        Node*       parent;

        Node(const std::string& k, const std::string& tr, const std::string& note,
             const std::string& example, const std::string& tag, EasterEgg* e)
            : key(k), translation(tr), campusNote(note), exampleSentence(example),
              gimmickTag(tag), egg(e), color(NodeColor::RED),  // node baru selalu RED
              left(nullptr), right(nullptr), parent(nullptr) {}
    };

    // Hasil pencarian: node + info warna & kedalaman (root = depth 0)
    struct SearchResult {
        Node*       node  = nullptr;
        NodeColor   color = NodeColor::BLACK;
        int         depth = -1;
        bool        found = false;
        const char* colorName() const {
            return color == NodeColor::RED ? "RED" : "BLACK";
        }
    };

    RedBlackTree() : root_(nullptr), size_(0) {}
    ~RedBlackTree() { destroy(root_); root_ = nullptr; }

    // Tree memiliki pointer mentah -> larang copy agar tidak double-free
    RedBlackTree(const RedBlackTree&)            = delete;
    RedBlackTree& operator=(const RedBlackTree&) = delete;

    // ------------------------------------------------------------------
    //  insert: return true jika node baru, false jika key sudah ada
    //  (kalau sudah ada, datanya di-update). Kompleksitas O(log N).
    // ------------------------------------------------------------------
    bool insert(const std::string& key, const std::string& translation,
                const std::string& campusNote = "",
                const std::string& exampleSentence = "",
                const std::string& gimmickTag = "",
                EasterEgg* egg = nullptr) {
        Node* parent = nullptr;
        Node* cur    = root_;
        while (cur) {
            parent = cur;
            int c = compareCI(key, cur->key);
            if (c == 0) {  // duplikat -> update data
                cur->translation     = translation;
                cur->campusNote      = campusNote;
                cur->exampleSentence = exampleSentence;
                cur->gimmickTag      = gimmickTag;
                cur->egg             = egg;
                return false;
            }
            cur = (c < 0) ? cur->left : cur->right;
        }

        Node* z = new Node(key, translation, campusNote, exampleSentence, gimmickTag, egg);
        z->parent = parent;
        if (!parent)                            root_ = z;
        else if (compareCI(key, parent->key) < 0) parent->left = z;
        else                                    parent->right = z;

        ++size_;
        insertFixup(z);
        return true;
    }

    // ------------------------------------------------------------------
    //  search: O(log N), case-insensitive, sekaligus warna & depth node
    // ------------------------------------------------------------------
    SearchResult search(const std::string& key) const {
        SearchResult r;
        Node* cur  = root_;
        int   depth = 0;
        while (cur) {
            int c = compareCI(key, cur->key);
            if (c == 0) {
                r.node  = cur;
                r.color = cur->color;
                r.depth = depth;
                r.found = true;
                return r;
            }
            cur = (c < 0) ? cur->left : cur->right;
            ++depth;
        }
        return r;  // found = false
    }

    // ------------------------------------------------------------------
    //  Autocomplete (bonus): in-order prefix search, hasil terurut A-Z.
    //  Subtree yang pasti tidak memuat prefix dilewati -> O(log N + m).
    // ------------------------------------------------------------------
    std::vector<Node*> prefixSearch(const std::string& prefix, std::size_t maxResults = 8) const {
        std::vector<Node*> out;
        if (prefix.empty()) return out;
        prefixRec(root_, toLower(prefix), maxResults, out);
        return out;
    }

    // ------------------------------------------------------------------
    //  Utilitas
    // ------------------------------------------------------------------
    std::size_t size()  const { return size_; }
    bool        empty() const { return size_ == 0; }
    int         height() const { return heightRec(root_); }

    // Cek 5 properti RBT (untuk debugging / bukti di laporan)
    bool verify() const {
        if (!root_) return true;
        if (root_->color != NodeColor::BLACK) return false;   // properti 2
        int bh = 0;
        return verifyRec(root_, bh);                          // properti 4 & 5
    }

    // ------------------------------------------------------------------
    //  Helper string case-insensitive (publik agar bisa dipakai UI)
    // ------------------------------------------------------------------
    static std::string toLower(const std::string& s) {
        std::string r = s;
        for (char& ch : r)
            if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
        return r;
    }

private:
    Node*       root_;
    std::size_t size_;

    // Bandingkan dua string tanpa membedakan huruf besar/kecil (tanpa alokasi)
    static int compareCI(const std::string& a, const std::string& b) {
        std::size_t n = a.size() < b.size() ? a.size() : b.size();
        for (std::size_t i = 0; i < n; ++i) {
            char ca = a[i], cb = b[i];
            if (ca >= 'A' && ca <= 'Z') ca = static_cast<char>(ca - 'A' + 'a');
            if (cb >= 'A' && cb <= 'Z') cb = static_cast<char>(cb - 'A' + 'a');
            if (ca != cb) return (static_cast<unsigned char>(ca) < static_cast<unsigned char>(cb)) ? -1 : 1;
        }
        if (a.size() == b.size()) return 0;
        return a.size() < b.size() ? -1 : 1;
    }

    // ---------------------------- Rotasi ------------------------------
    //      x                y
    //       \      ==>     /
    //        y            x
    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left) y->left->parent = x;
        y->parent = x->parent;
        if (!x->parent)              root_ = y;
        else if (x == x->parent->left) x->parent->left = y;
        else                         x->parent->right = y;
        y->left   = x;
        x->parent = y;
    }

    void rightRotate(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        if (x->right) x->right->parent = y;
        x->parent = y->parent;
        if (!y->parent)              root_ = x;
        else if (y == y->parent->left) y->parent->left = x;
        else                         y->parent->right = x;
        x->right  = y;
        y->parent = x;
    }

    // ------------------------- Insert fix-up --------------------------
    void insertFixup(Node* z) {
        while (z->parent && z->parent->color == NodeColor::RED) {
            Node* p = z->parent;
            Node* g = p->parent;  // pasti ada: p RED berarti p bukan root

            if (p == g->left) {
                Node* uncle = g->right;
                if (uncle && uncle->color == NodeColor::RED) {
                    // Kasus 1: paman RED -> recolor, naik ke kakek
                    p->color = NodeColor::BLACK;
                    uncle->color = NodeColor::BLACK;
                    g->color = NodeColor::RED;
                    z = g;
                } else {
                    if (z == p->right) {          // Kasus 2: segitiga -> rotasi kiri
                        z = p;
                        leftRotate(z);
                        p = z->parent;
                    }
                    p->color = NodeColor::BLACK;  // Kasus 3: garis lurus -> rotasi kanan
                    g->color = NodeColor::RED;
                    rightRotate(g);
                }
            } else {  // cermin
                Node* uncle = g->left;
                if (uncle && uncle->color == NodeColor::RED) {
                    p->color = NodeColor::BLACK;
                    uncle->color = NodeColor::BLACK;
                    g->color = NodeColor::RED;
                    z = g;
                } else {
                    if (z == p->left) {
                        z = p;
                        rightRotate(z);
                        p = z->parent;
                    }
                    p->color = NodeColor::BLACK;
                    g->color = NodeColor::RED;
                    leftRotate(g);
                }
            }
        }
        root_->color = NodeColor::BLACK;  // properti 2: root selalu BLACK
    }

    // --------------------------- Rekursif -----------------------------
    // Post-order: hapus anak dulu baru diri sendiri -> tidak ada double-free.
    // CATATAN: EasterEgg* TIDAK di-delete di sini karena dimiliki main.cpp
    // dan bisa dipakai bersama oleh dua tree (ID->EN dan EN->ID).
    static void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    static void prefixRec(Node* n, const std::string& prefix, std::size_t maxResults,
                          std::vector<Node*>& out) {
        if (!n || out.size() >= maxResults) return;
        std::string k = toLower(n->key);
        int c = k.compare(0, prefix.size(), prefix);  // bandingkan awal key dgn prefix

        if (c >= 0) prefixRec(n->left, prefix, maxResults, out);   // kiri mungkin cocok
        if (c == 0 && out.size() < maxResults) out.push_back(n);   // in-order: kunjungi node
        if (c <= 0) prefixRec(n->right, prefix, maxResults, out);  // kanan mungkin cocok
    }

    static int heightRec(const Node* n) {
        if (!n) return 0;
        int l = heightRec(n->left), r = heightRec(n->right);
        return 1 + (l > r ? l : r);
    }

    // Return false jika melanggar; bh = black-height subtree
    static bool verifyRec(const Node* n, int& bh) {
        if (!n) { bh = 1; return true; }
        if (n->color == NodeColor::RED) {  // properti 4: RED tidak boleh punya anak RED
            if ((n->left && n->left->color == NodeColor::RED) ||
                (n->right && n->right->color == NodeColor::RED)) return false;
        }
        int lb = 0, rb = 0;
        if (!verifyRec(n->left, lb) || !verifyRec(n->right, rb)) return false;
        if (lb != rb) return false;        // properti 5: black-height sama
        bh = lb + (n->color == NodeColor::BLACK ? 1 : 0);
        return true;
    }
};