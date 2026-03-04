#include <iostream>
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <ctime>

// A Treap Node
struct TreapNode
{
    int32_t k;      // Długość segmentu
    char c;         // Znak w segmencie

    int32_t priority; // Losowy priorytet dla własności kopca
    int32_t size;     // Całkowita liczba znaków w poddrzewie (k + size(left) + size(right))
    int32_t max_k;    // Maksymalna wartość 'k' w poddrzewie

    TreapNode *left, *right;

    TreapNode(int32_t key, char ch) : 
        k(key), c(ch), priority(std::rand()), size(key), max_k(key), 
        left(nullptr), right(nullptr) {}
};

int32_t get_size(TreapNode* t) {
    return t ? t->size : 0;
}

int32_t get_max_k(TreapNode* t) {
    return t ? t->max_k : 0;
}

void update_node(TreapNode* t) {
    if (!t) return;
    t->size = t->k + get_size(t->left) + get_size(t->right);
    t->max_k = std::max({t->k, get_max_k(t->left), get_max_k(t->right)});
}

// Łączy dwa treapy 'l' i 'r' w jeden.
// wszystkie pozycje w 'l' muszą być mniejsze niż w 'r'.
TreapNode* merge(TreapNode* l, TreapNode* r) {
    if (!l) return r;
    if (!r) return l;

    if (l->priority > r->priority) {
        l->right = merge(l->right, r);
        update_node(l);
        return l;
    } else {
        r->left = merge(l, r->left);
        update_node(r);
        return r;
    }
}

// Dzieli treap 't' na dwa: 'l' i 'r'.
// 'l' będzie zawierać pierwsze 'pos' znaków.
// 'r' będzie zawierać resztę.
void split(TreapNode* t, int32_t pos, TreapNode*& l, TreapNode*& r) {
    if (!t) {
        l = r = nullptr;
        return;
    }

    int32_t left_size = get_size(t->left);

    if (pos <= left_size) {
        split(t->left, pos, l, t->left);
        r = t;
    } else if (pos > left_size + t->k) {
        split(t->right, pos - left_size - t->k, t->right, r);
        l = t;
    } else {
        int32_t left_part_k = pos - left_size;
        int32_t right_part_k = t->k - left_part_k;

        if(left_part_k > 0) {
            t->k = left_part_k;
            l = t;
        } else {
            l = t->left;
            t->left = nullptr;
        }

        if (right_part_k > 0) {
            TreapNode* new_right_node = new TreapNode(right_part_k, t->c);
            r = merge(new_right_node, t->right);
        } else {
            r = t->right;
        }
        t->right = nullptr;

        if(left_part_k <= 0) {
            delete t;
        }
    }

    update_node(l);
    update_node(r);
}

TreapNode* insert(TreapNode* root, int32_t pos, int32_t k, char c) {
    TreapNode* new_node = new TreapNode(k, c);

    TreapNode *left_part, *right_part;
    split(root, pos, left_part, right_part);

    TreapNode* temp = merge(left_part, new_node);
    return merge(temp, right_part);
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::srand(std::time(0));

    int32_t Q;
    std::cin >> Q;

    TreapNode *tree = nullptr;

    for (int32_t i = 0; i < Q; ++i) {
        int32_t p, k;
        char c;
        std::cin >> p >> k >> c;

        tree = insert(tree, p, k, c);
        std::cout << tree->max_k << "\n";
    }

    return 0;
}