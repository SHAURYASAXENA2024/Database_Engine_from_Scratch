//! Disk Btree data structrue implemenataion
// We can use many good data structure 
// BTREE
// C++ Program to Implement B-Tree
#include <iostream>
using namespace std;

// class for the node present in a B-Tree
template <typename T, int ORDER>
class BTreeNode {
public:
// Array of keys
    T keys[ORDER - 1]; 
    // Array of child pointers
    BTreeNode* children[ORDER]; 
     // Current number of keys
    int n;
    // True if leaf node, false otherwise
    bool leaf; 

    BTreeNode(bool isLeaf = true) : n(0), leaf(isLeaf) {
        for (int i = 0; i < ORDER; i++)
            children[i] = nullptr;
    }
};

// class for B-Tree
template <typename T, int ORDER>
class BTree {
private:
    BTreeNode<T, ORDER>* root; // Pointer to root node

    // Function to split a full child node
    void splitChild(BTreeNode<T, ORDER>* x, int i) {
        BTreeNode<T, ORDER>* y = x->children[i];
        BTreeNode<T, ORDER>* z = new BTreeNode<T, ORDER>(y->leaf);
        z->n = ORDER / 2 - 1;

        for (int j = 0; j < ORDER / 2 - 1; j++)
            z->keys[j] = y->keys[j + ORDER / 2];

        if (!y->leaf) {
            for (int j = 0; j < ORDER / 2; j++)
                z->children[j] = y->children[j + ORDER / 2];
        }

        y->n = ORDER / 2 - 1;

        for (int j = x->n; j >= i + 1; j--)
            x->children[j + 1] = x->children[j];

        x->children[i + 1] = z;

        for (int j = x->n - 1; j >= i; j--)
            x->keys[j + 1] = x->keys[j];

        x->keys[i] = y->keys[ORDER / 2 - 1];
        x->n = x->n + 1;
    }

    // Function to insert a key in a non-full node
    void insertNonFull(BTreeNode<T, ORDER>* x, T k) {
        int i = x->n - 1;

        if (x->leaf) {
            while (i >= 0 && k < x->keys[i]) {
                x->keys[i + 1] = x->keys[i];
                i--;
            }

            x->keys[i + 1] = k;
            x->n = x->n + 1;
        } else {
            while (i >= 0 && k < x->keys[i])
                i--;

            i++;
            if (x->children[i]->n == ORDER - 1) {
                splitChild(x, i);

                if (k > x->keys[i])
                    i++;
            }
            insertNonFull(x->children[i], k);
        }
    }

    // Function to traverse the tree
    void traverse(BTreeNode<T, ORDER>* x) {
        int i;
        for (i = 0; i < x->n; i++) {
            if (!x->leaf)
                traverse(x->children[i]);
            cout << " " << x->keys[i];
        }

        if (!x->leaf)
            traverse(x->children[i]);
    }

    // Function to search a key in the tree
    BTreeNode<T, ORDER>* search(BTreeNode<T, ORDER>* x, T k) {
        int i = 0;
        while (i < x->n && k > x->keys[i])
            i++;

        if (i < x->n && k == x->keys[i])
            return x;

        if (x->leaf)
            return nullptr;

        return search(x->children[i], k);
    }

    // Function to find the predecessor
    T getPredecessor(BTreeNode<T, ORDER>* node, int idx) {
        BTreeNode<T, ORDER>* current = node->children[idx];
        while (!current->leaf)
            current = current->children[current->n];
        return current->keys[current->n - 1];
    }

    // Function to find the successor
    T getSuccessor(BTreeNode<T, ORDER>* node, int idx) {
        BTreeNode<T, ORDER>* current = node->children[idx + 1];
        while (!current->leaf)
            current = current->children[0];
        return current->keys[0];
    }

    // Function to fill child node
    void fill(BTreeNode<T, ORDER>* node, int idx) {
        if (idx != 0 && node->children[idx - 1]->n >= ORDER / 2)
            borrowFromPrev(node, idx);
        else if (idx != node->n && node->children[idx + 1]->n >= ORDER / 2)
            borrowFromNext(node, idx);
        else {
            if (idx != node->n)
                merge(node, idx);
            else
                merge(node, idx - 1);
        }
    }

    // Function to borrow from previous sibling
    void borrowFromPrev(BTreeNode<T, ORDER>* node, int idx) {
        BTreeNode<T, ORDER>* child = node->children[idx];
        BTreeNode<T, ORDER>* sibling = node->children[idx - 1];

        for (int i = child->n - 1; i >= 0; --i)
            child->keys[i + 1] = child->keys[i];

        if (!child->leaf) {
            for (int i = child->n; i >= 0; --i)
                child->children[i + 1] = child->children[i];
        }

        child->keys[0] = node->keys[idx - 1];

        if (!child->leaf)
            child->children[0] = sibling->children[sibling->n];

        node->keys[idx - 1] = sibling->keys[sibling->n - 1];

        child->n += 1;
        sibling->n -= 1;
    }

    // Function to borrow from next sibling
    void borrowFromNext(BTreeNode<T, ORDER>* node, int idx) {
        BTreeNode<T, ORDER>* child = node->children[idx];
        BTreeNode<T, ORDER>* sibling = node->children[idx + 1];

        child->keys[child->n] = node->keys[idx];

        if (!child->leaf)
            child->children[child->n + 1] = sibling->children[0];

        node->keys[idx] = sibling->keys[0];

        for (int i = 1; i < sibling->n; ++i)
            sibling->keys[i - 1] = sibling->keys[i];

        if (!sibling->leaf) {
            for (int i = 1; i <= sibling->n; ++i)
                sibling->children[i - 1] = sibling->children[i];
        }

        child->n += 1;
        sibling->n -= 1;
    }

    // Function to merge two nodes
    void merge(BTreeNode<T, ORDER>* node, int idx) {
        BTreeNode<T, ORDER>* child = node->children[idx];
        BTreeNode<T, ORDER>* sibling = node->children[idx + 1];

        child->keys[ORDER / 2 - 1] = node->keys[idx];

        for (int i = 0; i < sibling->n; ++i)
            child->keys[i + ORDER / 2] = sibling->keys[i];

        if (!child->leaf) {
            for (int i = 0; i <= sibling->n; ++i)
                child->children[i + ORDER / 2] = sibling->children[i];
        }

        for (int i = idx + 1; i < node->n; ++i)
            node->keys[i - 1] = node->keys[i];

        for (int i = idx + 2; i <= node->n; ++i)
            node->children[i - 1] = node->children[i];

        child->n += sibling->n + 1;
        node->n--;

        delete sibling;
    }

    // Function to remove a key from a non-leaf node
    void removeFromNonLeaf(BTreeNode<T, ORDER>* node, int idx) {
        T k = node->keys[idx];

        if (node->children[idx]->n >= ORDER / 2) {
            T pred = getPredecessor(node, idx);
            node->keys[idx] = pred;
            remove(node->children[idx], pred);
        } else if (node->children[idx + 1]->n >= ORDER / 2) {
            T succ = getSuccessor(node, idx);
            node->keys[idx] = succ;
            remove(node->children[idx + 1], succ);
        } else {
            merge(node, idx);
            remove(node->children[idx], k);
        }
    }

    // Function to remove a key from a leaf node
    void removeFromLeaf(BTreeNode<T, ORDER>* node, int idx) {
        for (int i = idx + 1; i < node->n; ++i)
            node->keys[i - 1] = node->keys[i];

        node->n--;
    }

    // Function to remove a key from the tree
    void remove(BTreeNode<T, ORDER>* node, T k) {
        int idx = 0;
        while (idx < node->n && node->keys[idx] < k)
            ++idx;

        if (idx < node->n && node->keys[idx] == k) {
            if (node->leaf)
                removeFromLeaf(node, idx);
            else
                removeFromNonLeaf(node, idx);
        } else {
            if (node->leaf) {
                cout << "The key " << k << " is not present in the tree\n";
                return;
            }

            bool flag = ((idx == node->n) ? true : false);

            if (node->children[idx]->n < ORDER / 2)
                fill(node, idx);

            if (flag && idx > node->n)
                remove(node->children[idx - 1], k);
            else
                remove(node->children[idx], k);
        }
    }

public:
    BTree() { root = new BTreeNode<T, ORDER>(true); }

    // Function to insert a key in the tree
    void insert(T k) {
        if (root->n == ORDER - 1) {
            BTreeNode<T, ORDER>* s = new BTreeNode<T, ORDER>(false);
            s->children[0] = root;
            root = s;
            splitChild(s, 0);
            insertNonFull(s, k);
        } else
            insertNonFull(root, k);
    }

    // Function to traverse the tree
    void traverse() {
        if (root != nullptr)
            traverse(root);
    }

    // Function to search a key in the tree
    BTreeNode<T, ORDER>* search(T k) {
        return (root == nullptr) ? nullptr : search(root, k);
    }

    // Function to remove a key from the tree
    void remove(T k) {
        if (!root) {
            cout << "The tree is empty\n";
            return;
        }

        remove(root, k);

        if (root->n == 0) {
            BTreeNode<T, ORDER>* tmp = root;
            if (root->leaf)
                root = nullptr;
            else
                root = root->children[0];

            delete tmp;
        }
    }
};

int main() {
    BTree<int, 3> t;

    t.insert(10);
    t.insert(20);
    t.insert(5);
    t.insert(6);
    t.insert(12);
    t.insert(30);
    t.insert(7);
    t.insert(17);

    cout << "Traversal of the constructed tree is: ";
    t.traverse();
    cout << endl;

    int k = 6;
    (t.search(k) != nullptr) ? cout << k << " is found" << endl
                             : cout << k << " is not found" << endl;

    k = 15;
    (t.search(k) != nullptr) ? cout << k << " is found" << endl
                             : cout << k << " is not found" << endl;

    t.remove(6);
    cout << "Traversal of the tree after removing 6: ";
    t.traverse();
    cout << endl;

    t.remove(13);
    cout << "Traversal of the tree after removing 13: ";
    t.traverse();
    cout << endl;

   

    return 0;
}
// B+ Tree data structrue implementation.
/**
 * B+ Tree — database-grade index structure
 *
 * Key design decisions:
 *   - copy-up (not push-up) for leaf splits: separator == first key of right child
 *   - internal node descent uses UPPER-BOUND so that a key equal to a separator
 *     correctly routes to the right child (which owns that key)
 *   - proactive fix-before-descend during delete (no parent pointer needed)
 *   - doubly-linked leaf chain for O(log n + k) range queries
 *
 * Complexity:
 *   search / insert / delete  O(log n)
 *   range query               O(log n + k)
 */

#include <cassert>
#include <functional>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

// ─────────────────────────────────────────────────────────────────────────────
// Node
// ─────────────────────────────────────────────────────────────────────────────
template<typename K, typename V, int Order>
struct Node {
    static_assert(Order >= 2, "Order must be >= 2");
    static constexpr int MAXK = 2*Order - 1;
    static constexpr int MINK = Order - 1;

    bool           is_leaf;
    std::vector<K> keys;
    std::vector<Node*> ch;    // internal: size == keys.size()+1
    std::vector<V> vals;      // leaf:     size == keys.size()
    Node* next = nullptr;
    Node* prev = nullptr;

    explicit Node(bool lf) : is_leaf(lf) {
        keys.reserve(MAXK + 1);
        if (lf) vals.reserve(MAXK + 1);
        else    ch.reserve(MAXK + 2);
    }
    bool full()  const { return (int)keys.size() == MAXK; }
    bool spare() const { return (int)keys.size() >  MINK; }
    bool deficit()const{ return (int)keys.size() <  MINK; }
};

// ─────────────────────────────────────────────────────────────────────────────
// BPlusTree
// ─────────────────────────────────────────────────────────────────────────────
template<typename K, typename V, int Order = 4>
class BPlusTree {
public:
    using N = Node<K,V,Order>;

    BPlusTree()  { root_ = new N(true); }
    ~BPlusTree() { destroy(root_); }
    BPlusTree(const BPlusTree&)            = delete;
    BPlusTree& operator=(const BPlusTree&) = delete;

    // ── Insert or overwrite ────────────────────────────────────────────────
    void insert(const K& k, const V& v) {
        if (root_->full()) {
            N* nr = new N(false);
            nr->ch.push_back(root_);
            split(nr, 0);
            root_ = nr;
        }
        bool added = false;
        ins(root_, k, v, added);
        if (added) ++sz_;
    }

    // ── Point search ──────────────────────────────────────────────────────
    std::optional<V> search(const K& k) const {
        const N* lf = descend(root_, k);
        int i = leaf_idx(lf, k);
        return i >= 0 ? std::optional<V>(lf->vals[i]) : std::nullopt;
    }

    // ── Range query [lo, hi] inclusive ───────────────────────────────────
    void range(const K& lo, const K& hi,
               std::function<void(const K&,const V&)> cb) const {
        const N* lf = descend(root_, lo);
        int s = lbound(lf->keys, lo);
        while (lf) {
            for (int i = s; i < (int)lf->keys.size(); ++i) {
                if (lf->keys[i] > hi) return;
                cb(lf->keys[i], lf->vals[i]);
            }
            lf = lf->next; s = 0;
        }
    }

    // ── Delete ────────────────────────────────────────────────────────────
    bool remove(const K& k) {
        bool rm = false;
        del(k, rm);
        // Shrink root if it became an empty internal node
        if (!root_->is_leaf && root_->keys.empty()) {
            N* old = root_;
            root_ = root_->ch[0];
            old->ch.clear();
            delete old;
        }
        if (rm) --sz_;
        return rm;
    }

    std::size_t size()  const { return sz_; }
    bool        empty() const { return sz_ == 0; }

    // ── Pretty print ──────────────────────────────────────────────────────
    void print() const { pr(root_, 0); }

    // ── Validate tree invariants (throws on violation) ────────────────────
    void validate() const {
        int ld = -1;
        val(root_, nullptr, nullptr, true, 0, ld);
    }

private:
    N*          root_ = nullptr;
    std::size_t sz_   = 0;

    // ── Index utilities ───────────────────────────────────────────────────

    // lower-bound: first i s.t. keys[i] >= k
    static int lbound(const std::vector<K>& keys, const K& k) {
        int lo = 0, hi = (int)keys.size();
        while (lo < hi) {
            int m = (lo + hi) >> 1;
            keys[m] < k ? lo = m + 1 : hi = m;
        }
        return lo;
    }

    // upper-bound: first i s.t. keys[i] > k  (== number of keys <= k)
    // Used for internal-node descent with copy-up separators:
    //   separator == first key of right child, so key == separator goes RIGHT.
    static int ubound(const std::vector<K>& keys, const K& k) {
        int lo = 0, hi = (int)keys.size();
        while (lo < hi) {
            int m = (lo + hi) >> 1;
            keys[m] <= k ? lo = m + 1 : hi = m;
        }
        return lo;
    }

    // Descend to the leaf that owns k
    N* descend(N* n, const K& k) const {
        while (!n->is_leaf) n = n->ch[ubound(n->keys, k)];
        return n;
    }
    const N* descend(const N* n, const K& k) const {
        while (!n->is_leaf) n = n->ch[ubound(n->keys, k)];
        return n;
    }

    // Return index in leaf if key found, else -1
    static int leaf_idx(const N* lf, const K& k) {
        int i = lbound(lf->keys, k);
        return (i < (int)lf->keys.size() && lf->keys[i] == k) ? i : -1;
    }

    // ── Split ─────────────────────────────────────────────────────────────
    // Split par->ch[ci] (which must be full). par must not be full.
    void split(N* par, int ci) {
        N* C = par->ch[ci];
        N* S = new N(C->is_leaf);
        int mid = Order - 1;

        if (C->is_leaf) {
            // Copy-up: S->keys[0] is duplicated into parent as separator
            S->keys = {C->keys.begin() + mid, C->keys.end()};
            S->vals = {C->vals.begin() + mid, C->vals.end()};
            C->keys.erase(C->keys.begin() + mid, C->keys.end());
            C->vals.erase(C->vals.begin() + mid, C->vals.end());
            // Maintain linked list
            S->next = C->next; S->prev = C;
            if (C->next) C->next->prev = S;
            C->next = S;
            // Promote copy of first key of S into parent
            par->keys.insert(par->keys.begin() + ci,     S->keys[0]);
            par->ch.insert  (par->ch.begin()   + ci + 1, S);
        } else {
            // Push-up: median key goes to parent only (not kept in children)
            K med = C->keys[mid];
            S->keys = {C->keys.begin() + mid + 1, C->keys.end()};
            S->ch   = {C->ch.begin()   + mid + 1, C->ch.end()};
            C->keys.erase(C->keys.begin() + mid, C->keys.end());
            C->ch.erase  (C->ch.begin()   + mid + 1, C->ch.end());
            par->keys.insert(par->keys.begin() + ci,     med);
            par->ch.insert  (par->ch.begin()   + ci + 1, S);
        }
    }

    // ── Insert (non-full node guaranteed by caller) ───────────────────────
    void ins(N* n, const K& k, const V& v, bool& added) {
        if (n->is_leaf) {
            int i = lbound(n->keys, k);
            if (i < (int)n->keys.size() && n->keys[i] == k) {
                n->vals[i] = v;   // overwrite
                added = false;
            } else {
                n->keys.insert(n->keys.begin() + i, k);
                n->vals.insert(n->vals.begin() + i, v);
                added = true;
            }
            return;
        }
        // Use upper-bound for descent (copy-up separators)
        int i = ubound(n->keys, k);
        if (n->ch[i]->full()) {
            split(n, i);
            // After split: n->keys[i] is the new separator
            // If k >= separator, descend right
            if (k >= n->keys[i]) ++i;
        }
        ins(n->ch[i], k, v, added);
    }

    // ── Delete (iterative, proactive fix) ────────────────────────────────
    void del(const K& k, bool& removed) {
        N* n = root_;
        if (n->is_leaf) {
            int i = leaf_idx(n, k);
            if (i < 0) { removed = false; return; }
            n->keys.erase(n->keys.begin() + i);
            n->vals.erase(n->vals.begin() + i);
            removed = true;
            return;
        }

        // Walk down; fix each child before descending
        while (!n->is_leaf) {
            int ci = ubound(n->keys, k);
            N* child = n->ch[ci];

            if (!child->spare()) {
                fix(n, ci);
                // After fix the root may have changed (if n==root_ and merged)
                // root_ is always updated inside fix() if needed.
                // Restart descent from root to avoid stale pointer.
                del(k, removed);
                return;
            }
            n = child;
        }
        // n is now a leaf with enough keys
        int i = leaf_idx(n, k);
        if (i < 0) { removed = false; return; }
        n->keys.erase(n->keys.begin() + i);
        n->vals.erase(n->vals.begin() + i);
        removed = true;
    }

    // Ensure par->ch[ci] has > MINK keys (borrow or merge)
    void fix(N* par, int ci) {
        int nc = (int)par->ch.size();
        N* L = (ci > 0)      ? par->ch[ci - 1] : nullptr;
        N* R = (ci < nc - 1) ? par->ch[ci + 1] : nullptr;

        if      (L && L->spare()) rot_right(par, ci);
        else if (R && R->spare()) rot_left (par, ci);
        else if (L)               merge    (par, ci - 1);
        else                      merge    (par, ci);

        // If par is the root and became empty, shrink
        if (par == root_ && par->keys.empty()) {
            N* old = root_;
            root_ = root_->ch[0];
            old->ch.clear();
            delete old;
        }
    }

    void rot_right(N* par, int ci) {
        N* C = par->ch[ci];
        N* L = par->ch[ci - 1];
        if (C->is_leaf) {
            C->keys.insert(C->keys.begin(), L->keys.back());
            C->vals.insert(C->vals.begin(), L->vals.back());
            L->keys.pop_back(); L->vals.pop_back();
            par->keys[ci - 1] = C->keys[0];    // update separator (copy-up)
        } else {
            C->keys.insert(C->keys.begin(), par->keys[ci - 1]);
            C->ch.insert  (C->ch.begin(),   L->ch.back());
            par->keys[ci - 1] = L->keys.back();
            L->keys.pop_back(); L->ch.pop_back();
        }
    }

    void rot_left(N* par, int ci) {
        N* C = par->ch[ci];
        N* R = par->ch[ci + 1];
        if (C->is_leaf) {
            C->keys.push_back(R->keys.front());
            C->vals.push_back(R->vals.front());
            R->keys.erase(R->keys.begin());
            R->vals.erase(R->vals.begin());
            par->keys[ci] = R->keys.front();    // update separator (copy-up)
        } else {
            C->keys.push_back(par->keys[ci]);
            C->ch.push_back  (R->ch.front());
            par->keys[ci] = R->keys.front();
            R->keys.erase(R->keys.begin());
            R->ch.erase  (R->ch.begin());
        }
    }

    // Merge ch[pos] and ch[pos+1]; result in ch[pos], ch[pos+1] freed.
    void merge(N* par, int pos) {
        N* L = par->ch[pos];
        N* R = par->ch[pos + 1];
        if (L->is_leaf) {
            for (int i = 0; i < (int)R->keys.size(); ++i) {
                L->keys.push_back(R->keys[i]);
                L->vals.push_back(R->vals[i]);
            }
            L->next = R->next;
            if (R->next) R->next->prev = L;
        } else {
            // Pull separator down
            L->keys.push_back(par->keys[pos]);
            for (auto& kk : R->keys) L->keys.push_back(kk);
            for (auto*  c : R->ch)   L->ch.push_back(c);
        }
        par->keys.erase(par->keys.begin() + pos);
        par->ch.erase  (par->ch.begin()   + pos + 1);
        R->ch.clear(); // prevent double-free of grandchildren
        delete R;
    }

    // ── Validate ──────────────────────────────────────────────────────────
    void val(const N* n, const K* lo, const K* hi,
             bool root, int depth, int& ld) const {
        int sz = (int)n->keys.size();
        if (!root && n->deficit()) throw std::runtime_error("underflow");
        if (sz > N::MAXK)          throw std::runtime_error("overflow");
        for (int i = 0; i + 1 < sz; ++i)
            if (!(n->keys[i] < n->keys[i+1]))
                throw std::runtime_error("keys not sorted");
        if (n->is_leaf) {
            if (ld == -1)    ld = depth;
            else if (depth != ld) throw std::runtime_error("leaf depth mismatch");
            if ((int)n->vals.size() != sz) throw std::runtime_error("vals count");
        } else {
            if ((int)n->ch.size() != sz + 1) throw std::runtime_error("children count");
            for (int i = 0; i <= sz; ++i) {
                const K* nl = (i == 0)  ? lo : &n->keys[i-1];
                const K* nh = (i == sz) ? hi : &n->keys[i];
                val(n->ch[i], nl, nh, false, depth + 1, ld);
            }
        }
    }

    // ── Memory & Print ────────────────────────────────────────────────────
    void destroy(N* n) {
        if (!n) return;
        if (!n->is_leaf) for (N* c : n->ch) destroy(c);
        delete n;
    }
    void pr(const N* n, int d) const {
        std::string ind(d * 4, ' ');
        std::cout << ind << (n->is_leaf ? "[L]" : "[I]") << " {";
        for (int i = 0; i < (int)n->keys.size(); ++i) {
            if (i) std::cout << ", ";
            std::cout << n->keys[i];
        }
        std::cout << "}\n";
        if (!n->is_leaf) for (const N* c : n->ch) pr(c, d+1);
    }
};

// ─────────────────────────────────────────────────────────────────────────────
// Tests
// ─────────────────────────────────────────────────────────────────────────────
static int PASS = 0, FAIL = 0;
#define CHK(c, m) do { \
    if (c) { ++PASS; } \
    else   { ++FAIL; std::cerr << "  FAIL: " << (m) << "\n"; } \
} while (0)

int main() {
    std::cout << "=== B+ Tree Test Suite ===\n\n";

    // ── Basic insert / search
    std::cout << "[test] insert / search\n";
    {
        BPlusTree<int,std::string,2> t;
        for (int x : {10,20,5,15,30,25,35,1,40,50})
            t.insert(x, "v" + std::to_string(x));
        t.validate();
        CHK(t.size() == 10,          "size 10");
        CHK(*t.search(25) == "v25",  "search 25");
        CHK(!t.search(99),           "search miss");
        CHK(*t.search(1)  == "v1",   "search 1");
        CHK(*t.search(50) == "v50",  "search 50");
    }

    // ── Overwrite
    std::cout << "[test] overwrite\n";
    {
        BPlusTree<int,int,3> t;
        t.insert(7, 100);
        t.insert(7, 200);
        CHK(t.size() == 1,    "overwrite size");
        CHK(*t.search(7) == 200, "overwrite val");
        t.validate();
    }

    // ── Range
    std::cout << "[test] range\n";
    {
        BPlusTree<int,int,3> t;
        for (int i = 1; i <= 20; ++i) t.insert(i, i * 10);
        std::vector<int> got;
        t.range(5, 10, [&](const int& k, const int&) { got.push_back(k); });
        CHK(got.size() == 6, "range size");
        CHK(got.front() == 5 && got.back() == 10, "range bounds");
        t.validate();
    }

    // ── Basic delete
    std::cout << "[test] basic delete\n";
    {
        BPlusTree<int,int,2> t;
        for (int i = 1; i <= 10; ++i) t.insert(i, i);
        CHK(t.remove(5),        "remove found");
        CHK(!t.remove(99),      "remove miss");
        CHK(!t.search(5),       "deleted absent");
        CHK(t.size() == 9,      "size after rm");
        t.validate();
    }

    // ── Delete all
    std::cout << "[test] delete all\n";
    {
        BPlusTree<int,int,2> t;
        for (int i = 1; i <= 15; ++i) t.insert(i, i);
        for (int i = 1; i <= 15; ++i) t.remove(i);
        CHK(t.empty(), "empty after delete all");
        t.validate();
    }

    // ── Reverse insert
    std::cout << "[test] reverse insert\n";
    {
        BPlusTree<int,int,3> t;
        for (int i = 100; i >= 1; --i) t.insert(i, i);
        CHK(t.size() == 100,      "reverse size");
        CHK(*t.search(42) == 42,  "reverse search");
        t.validate();
    }

    // ── Stress test
    std::cout << "[test] stress 2000 inserts / 1000 deletes\n";
    {
        BPlusTree<int,int,4> t;
        for (int i = 0; i < 2000; ++i) t.insert(i, i * i);
        for (int i = 1; i < 2000; i += 2) t.remove(i);   // delete odds
        CHK(t.size() == 1000, "stress size");
        t.validate();
        bool ok = true;
        for (int i = 0; i < 2000; ++i) {
            auto r = t.search(i);
            if (i % 2 == 0) { if (!r || *r != i*i) { ok=false; break; } }
            else             { if (r)               { ok=false; break; } }
        }
        CHK(ok, "stress lookups");
    }

    // ── Large order
    std::cout << "[test] large order=8 stress\n";
    {
        BPlusTree<int,int,8> t;
        for (int i = 500; i >= 0; --i) t.insert(i, i);
        for (int i = 0; i <= 500; i += 3) t.remove(i);
        t.validate();
        { int expected=0; for(int i=0;i<=500;++i) if(i%3!=0) ++expected; CHK(t.size()==(std::size_t)expected,"order8 size"); }
    }

    // ── Demo
    std::cout << "\n--- Demo: Order=3, keys 1..12 ---\n";
    {
        BPlusTree<int,std::string,3> demo;
        for (int i = 1; i <= 12; ++i) demo.insert(i, "v" + std::to_string(i));
        demo.print();

        std::cout << "\n--- Range [4, 8] ---\n";
        demo.range(4, 8, [](const int& k, const std::string& v) {
            std::cout << "  " << k << " -> " << v << "\n";
        });

        demo.remove(2); demo.remove(6); demo.remove(11);
        std::cout << "\n--- After removing 2, 6, 11 ---\n";
        demo.print();
        demo.validate();
    }

    std::cout << "\n=== " << PASS << " passed, " << FAIL << " failed ===\n";
    return FAIL == 0 ? 0 : 1;
}