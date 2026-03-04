#include <iostream>
#include <vector>
#include <cstdint>

constexpr int32_t MOD = 1'000'000'000;
int32_t MAXN;

//---- funkcja działa dla a,b,MOD <= 1e9
inline void add_mod(int32_t *a, const int32_t b, const int32_t mod) {
    *a += b;
    if (*a >= mod) *a -= mod;
}

inline void mergeNode(const int32_t* a, const int32_t* b, int32_t* out, int16_t k) {
    for (int16_t i = 0; i < k; ++i) {
        int32_t temp = 0;
        add_mod(&temp, a[i] + b[i], MOD);
        out[i] = temp;
    }
}

std::vector<int32_t> query(
    int16_t key_a, int16_t key_b, const std::vector<std::vector<int32_t>>& tree,
    const int16_t n, const int16_t k)
{
    std::vector<int32_t> wynik(k, 0);

    int a = MAXN + key_a;
    int b = MAXN + key_b;

    mergeNode(tree[a].data(), wynik.data(), wynik.data(), k);
    if (a != b)
        mergeNode(tree[b].data(), wynik.data(), wynik.data(), k);

    while ((a >> 1) != (b >> 1)) {
        if ((a & 1) == 0) // a jest lewym dzieckiem
            mergeNode(tree[a + 1].data(), wynik.data(), wynik.data(), k);
        if ((b & 1) == 1) // b jest prawym dzieckiem
            mergeNode(tree[b - 1].data(), wynik.data(), wynik.data(), k);

        a >>= 1;
        b >>= 1;
    }

    return wynik;
}

// gwarancja poprawanosci dla jednego uzycia na klucz
void insert(int16_t key, const int32_t *val, std::vector<std::vector<int32_t>> &tree,
            const int16_t n, const int16_t k)
{
    int a = MAXN;
    a += key;

    while (a >= 1)
    {
        mergeNode(tree[a].data(), val, tree[a].data(), k);
        a >>= 1;
    }
}

int main(void)
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int16_t n;
    int16_t k;
    std::cin >> n >> k;

    std::vector<int16_t> a(n);
    for (int _ = 0; _ < n; ++_) std::cin >> a[_];

    // MAXN => najmniejsza potega 2 wieksza od n
    MAXN = 1;
    while (MAXN <= n) MAXN <<= 1;

    // iteracyjne drzewo przedzialowe
    std::vector<std::vector<int32_t>>przedz(2*MAXN, std::vector<int32_t>(k,0));

    for (int i = 0; i < n; ++i)
    {
        int16_t key = a[i];
        std::vector<int32_t> dp = query(key, n, przedz, n, k);


        for (int j = k-1; j >= 1; --j) dp[j] = dp[j-1];
        dp[0] = 1;

        insert(key, dp.data(), przedz, n, k);
    }

    int32_t wynik = przedz[1][k-1];

    std::cout << wynik;
    return 0;
}