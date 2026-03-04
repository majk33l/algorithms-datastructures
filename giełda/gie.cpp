#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <cstdint>
#include <climits>

#define IO_SYNC()                                                   \
    do{                                                             \
        std::ios::sync_with_stdio(false);                           \
        std::cin.tie(nullptr);                                      \
    } while(0)

int32_t MAXY;

typedef struct {
    int32_t x1,y1;
    int32_t x2,y2;
    int32_t no_Trees;
    int32_t first_val;
} Block;

enum typeEvent {STOCK_PRICE, BLOCKSTART, BLOCKEND};

typedef struct {
    int32_t x,y;
    Block *block;    // null if event type == STOCK_PRICE
    typeEvent type;
} Event;

bool event_comparator_C(Event *e1, Event *e2)
{
    int32_t temp1 = e1 -> x; if (e1 -> type == BLOCKSTART) --temp1;
    int32_t temp2 = e2 -> x; if (e2 -> type == BLOCKSTART) --temp2;

    if (temp1 == temp2)
        return e1 -> type < e2 -> type;
    else
        return temp1 < temp2;
}

bool event_comparator_Q(Event *e1, Event *e2)
{
    if (e1 -> x == e2 -> x)
        return e1 -> type > e2 -> type;
    else
        return e1 -> x < e2 -> x;
}

inline void mergeNode_C(const int32_t a, const int32_t b, int32_t* out)
{
    *out = a + b;
}

inline void mergeNode_Q(const int32_t a, const int32_t b, int32_t* out)
{
    *out = std::min(a,b);
}

int32_t query_C(const int32_t key_a, const int32_t key_b, const int32_t y, const std::vector<int32_t> &tree)
{
    int32_t wynik = 0;

    int a = MAXY + key_a;
    int b = MAXY + key_b;

    mergeNode_C(tree[a], wynik, &wynik);
    if (a != b)
        mergeNode_C(tree[b], wynik, &wynik);

    while ((a >> 1) != (b >> 1)) {
        if ((a & 1) == 0) // a jest lewym dzieckiem
            mergeNode_C(tree[a + 1], wynik, &wynik);
        if ((b & 1) == 1) // b jest prawym dzieckiem
            mergeNode_C(tree[b - 1], wynik, &wynik);

        a >>= 1;
        b >>= 1;
    }

    return wynik;
}

int32_t query_Q(const int32_t key_a, const int32_t key_b, const int32_t y, const std::vector<int32_t> &tree)
{
    int32_t wynik = INT32_MAX;

    int a = MAXY + key_a;
    int b = MAXY + key_b;

    mergeNode_Q(tree[a], wynik, &wynik);
    if (a != b)
        mergeNode_Q(tree[b], wynik, &wynik);

    while ((a >> 1) != (b >> 1)) {
        if ((a & 1) == 0) // a jest lewym dzieckiem
            mergeNode_Q(tree[a + 1], wynik, &wynik);
        if ((b & 1) == 1) // b jest prawym dzieckiem
            mergeNode_Q(tree[b - 1], wynik, &wynik);

        a >>= 1;
        b >>= 1;
    }

    return wynik;
}

void insert_C(const int32_t key, const int32_t y, std::vector<int32_t> &tree)
{
    int a = MAXY;
    a += key;

    while (a >= 1)
    {
        tree[a] += 1;
        a >>= 1;
    }
}

void insert_Q(const int32_t key, const int32_t val, const int32_t y, std::vector<int32_t> &tree)
{
    int a = MAXY;
    a += key;

    while (a >= 1)
    {
        tree[a] = std::min(val,tree[a]);
        a >>= 1;
    }
}

int main(void) {
    IO_SYNC();

    /*
    * Wczytaj stałe
    */

    int32_t n,m;
    std::cin >> n >> m;
    int32_t NEVENTS = n + 2 * m;

    std::vector<Event*> events(NEVENTS);
    std::vector<Block *> blocks(m);

    std::vector<int32_t> y_vals;
    y_vals.reserve(n + 2 * m);

    /*
    * wczytaj dane
    */

    int32_t event_index = 0;
    for (int i = 0; i < n; ++i)
    {
        int32_t y;
        std::cin >> y;
        events[event_index] = (Event *) malloc(sizeof(Event));
        events[event_index] -> x = i + 1;
        events[event_index] -> y = y;
        events[event_index] -> type = STOCK_PRICE;
        events[event_index] -> block = nullptr;
        y_vals.push_back(y);
        ++event_index;
    }

    for (int _ = 0; _ < m; ++_)
    {
        int32_t x1,y1,x2,y2;
        std::cin >> x1 >> x2 >> y1 >> y2;

        blocks[_] = new Block;
        blocks[_] -> no_Trees = 0;
        blocks[_] -> x1 = x1;
        blocks[_] -> x2 = x2;
        blocks[_] -> y1 = y1;
        blocks[_] -> y2 = y2;

        events[event_index] = new Event;
        events[event_index] -> x = x1;
        events[event_index] -> y = y1;
        events[event_index] -> type = BLOCKSTART;
        events[event_index] -> block = blocks[_];
        y_vals.push_back(y1);
        ++event_index;

        events[event_index] = new Event;
        events[event_index] -> x = x2;
        events[event_index] -> y = y2;
        events[event_index] -> type = BLOCKEND;
        events[event_index] -> block = blocks[_];
        y_vals.push_back(y2);
        ++event_index;
    }

    /*
    * Kompresja wspolzednych y
    */

    sort(y_vals.begin(), y_vals.end());
    y_vals.erase(unique(y_vals.begin(), y_vals.end()), y_vals.end());
    auto yCompressed= [&](int32_t x){return int32_t(lower_bound(y_vals.begin(), y_vals.end(), x) - y_vals.begin()) + 1;};

    /*
    * Tworzenie iteracyjnego drzewa przedziałowego dla zapytan C
    */

    MAXY = 1;
    while (MAXY <= (int32_t)y_vals.size()) MAXY <<= 1;
    std::vector<int32_t>iter_tree(2*MAXY, 0);

    /*
    * sortowanie eventow dla zapytania C
    */

    std::sort(events.begin(), events.end(), event_comparator_C);

    /*
    * zapytania C
    */

    for (int i = 0; i < NEVENTS; ++i)
    {
        Event *e = events[i];
        if (e -> type == STOCK_PRICE) insert_C(yCompressed(e -> y), n, iter_tree);
        else
        {
            int32_t notrees = query_C(yCompressed(e -> block -> y1),
                                    yCompressed(e -> block -> y2),
                                    n, iter_tree);
            if (e -> type == BLOCKEND) e -> block -> no_Trees += notrees;
            else e -> block -> no_Trees -= notrees; //BLOCKSTART
        }
    }

    /*
    * Tworzenie iteracyjnego drzewa przedziałowego dla zapytan Q
    */

    std::fill(iter_tree.begin(), iter_tree.end(), INT32_MAX);

    /*
    * sortowanie eventow dla zapytania Q
    */

    std::sort(events.begin(), events.end(), event_comparator_Q);

    /*
    * zapytania Q
    */

    for (int i = NEVENTS - 1; i >= 0; --i)
    {
        Event *e = events[i];
        if (e -> type == STOCK_PRICE) insert_Q(yCompressed(e -> y), e -> x, n, iter_tree);
        else if (e -> type == BLOCKSTART)
        {
            int32_t first_val_index = query_Q(yCompressed(e -> block -> y1),
                                    yCompressed(e -> block -> y2),
                                    n, iter_tree);

            if (first_val_index > e -> block -> x2) first_val_index = -1;
            e -> block -> first_val = first_val_index;
        }
    }

    for (int32_t i = 0; i < m; ++i) std::cout << blocks[i] -> first_val << " " << blocks[i] -> no_Trees << "\n";

    return 0;
}