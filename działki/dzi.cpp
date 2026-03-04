#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <cstdint>
#include <climits>

int32_t MAXY;

typedef struct {
    int32_t x1,y1;
    int32_t x2,y2;
    int32_t no_Trees;
} Block;

enum typeEvent {TREE, BLOCKSTART, BLOCKEND};

typedef struct {
    int32_t x,y;
    Block *block;    // null if event type == TREE
    typeEvent type;
} Event;

bool event_comparator(Event *e1, Event *e2)
{
    if (e1 -> x == e2 -> x) 
        return e1 -> type < e2 -> type;
    else
        return e1 -> x < e2 -> x;
}

inline void mergeNode(const int32_t a, const int32_t b, int32_t* out) {
    *out = a + b;
}

int32_t query(const int32_t key_a, const int32_t key_b, const int32_t y, const std::vector<int32_t> &tree)
{
    int32_t wynik = 0;

    int a = MAXY + key_a;
    int b = MAXY + key_b;

    mergeNode(tree[a], wynik, &wynik);
    if (a != b)
        mergeNode(tree[b], wynik, &wynik);

    while ((a >> 1) != (b >> 1)) {
        if ((a & 1) == 0) // a jest lewym dzieckiem
            mergeNode(tree[a + 1], wynik, &wynik);
        if ((b & 1) == 1) // b jest prawym dzieckiem
            mergeNode(tree[b - 1], wynik, &wynik);

        a >>= 1;
        b >>= 1;
    }

    return wynik;
}

void insert(const int32_t key, const int32_t y, std::vector<int32_t> &tree)
{
    int a = MAXY;
    a += key;

    while (a >= 1)
    {
        tree[a] += 1;
        a >>= 1;
    }
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    // Wczytaj stale m i n
    int32_t n,m;
    std::cin >> n >> m;
    int32_t NEVENTS = n + 2 * m;

    // Stworz liste wydarzen na planszy i dzialek
    std::vector<Event*> events(NEVENTS);
    std::vector<Block *> blocks(m);

    // Lista wartosci y - potrzebna do kompresji wspolrzednych
    std::vector<int32_t> y_vals;
    y_vals.reserve(n + 2 * m);

    int32_t event_index = 0;
    for (int _ = 0; _ < n; ++_)
    {
        int32_t x,y;
        std::cin >> x >> y;
        events[event_index] = (Event *) malloc(sizeof(Event));
        events[event_index] -> x = x;
        events[event_index] -> y = y;
        events[event_index] -> type = TREE;
        events[event_index] -> block = nullptr;
        y_vals.push_back(y);
        ++event_index;
    }

    for (int _ = 0; _ < m; ++_)
    {
        int32_t x1,y1,x2,y2;
        std::cin >> x1 >> x2 >> y1 >> y2;
        
        //UWAGA x moze byc rowny -1, trzeba to uwzglednic pozniej
        blocks[_] = (Block *) malloc(sizeof(Block));
        blocks[_] -> no_Trees = 0;
        blocks[_] -> x1 = x1;
        blocks[_] -> x2 = x2;
        blocks[_] -> y1 = y1;
        blocks[_] -> y2 = y2;

        events[event_index] = (Event *) malloc(sizeof(Event));
        events[event_index] -> x = x1 - 1; 
        events[event_index] -> y = y1;
        events[event_index] -> type = BLOCKSTART;
        events[event_index] -> block = blocks[_];
        y_vals[event_index] = y1;
        y_vals.push_back(y1);
        ++event_index;

        events[event_index] = (Event *) malloc(sizeof(Event));
        events[event_index] -> x = x2;
        events[event_index] -> y = y2;
        events[event_index] -> type = BLOCKEND;
        events[event_index] -> block = blocks[_];
        y_vals[event_index] = y2;
        y_vals.push_back(y2);
        ++event_index;
    }

    // Stworz mape kompresji wspolrzednych y
    std::sort(y_vals.begin(), y_vals.end());
    y_vals.erase(std::unique(y_vals.begin(), y_vals.end()), y_vals.end());
    std::map<int32_t, int32_t> yCompressed;
    
    for (int32_t i = 0; i < (int32_t)y_vals.size(); ++i) yCompressed[y_vals[i]] = i;
    
    std::sort(events.begin(), events.end(), event_comparator);
    
    // Iteracyjne drzewo przedzialowe
    MAXY = 1;
    while (MAXY <= (int32_t)y_vals.size()) MAXY <<= 1;
    std::vector<int32_t>iter_tree(2*MAXY, 0);

    for (int i = 0; i < NEVENTS; ++i)
    {
        Event *e = events[i];
        if (e -> type == TREE) insert(yCompressed[e -> y], n, iter_tree);
        else if (e -> block -> x1 >= 0)
        {
            int32_t notrees = query(yCompressed[e -> block -> y1],
                                    yCompressed[e -> block -> y2],
                                    n, iter_tree);
            if (e -> type == BLOCKEND) e -> block -> no_Trees += notrees;
            else e -> block -> no_Trees -= notrees; // BLOCKSTART
        }
    }

    for (int _ = 0; _ < m; ++_) std::cout << blocks[_] -> no_Trees << "\n";

    return 0;
}