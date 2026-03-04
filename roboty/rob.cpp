#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <climits>

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int32_t n,m;
    int64_t sum= 0;
    std::cin >> n >> m;
    std::vector<int32_t>rr(n),tt(3*n);

    for (int32_t _ = 0; _ < n; ++_) {
        std::cin >> rr[_];
        sum += rr[_];
    }
    for (int32_t _ = n; _ < 2*n; ++_) std::cin >> tt[_];

    std::sort(rr.begin(), rr.end());
    std::sort(tt.begin() + n, tt.begin() + 2*n);
    for (int32_t _ = n; _ < 2*n; ++_) {
        tt[_ - n] = tt[_] - m;
        tt[_ + n] = tt[_] + m;
    }

    std::vector<int64_t>delta_rr_tt(2*n + 2, 0);

    delta_rr_tt[0] += sum;

    int32_t k = 0;
    for (int32_t i = 0; i < n; ++i) {
        int32_t rr_i = rr[i];
        
        while (tt[k] <= rr_i) ++k;

        //tt_index - i "stoi na pierwsdzym -1"
        delta_rr_tt[k - i] -= 2 * rr_i;
    }

    delta_rr_tt[2*n + 1] += sum;

    k = 0;
    
    for (int32_t j = 0; j < 3*n; ++j) {
        //mozliwe zakresy przesuniec dla j
        int32_t min_shift, max_shift;
        min_shift = std::max(0, j - n + 1);
        max_shift = std::min(2*n + 1, j + 1);
        
        //mozliwe indexy w rr odpowiadajace przesuniecia
        int32_t max_index = j - min_shift;

        int32_t tt_j = tt[j];

        while (k <= max_index && rr[k] < tt_j) ++k;

        //cross_shift = j - k + 1;

        delta_rr_tt[min_shift] -= tt_j;
        delta_rr_tt[max_shift] -= tt_j;
        delta_rr_tt[j - k + 1] += int64_t(2) * tt_j;
    }

    sum = 0;
    int64_t min_sum = INT64_MAX;
    for (int32_t _ = 0; _ <= 2*n; ++_) {
        sum += delta_rr_tt[_];
        if (sum < min_sum) min_sum = sum;
    }

    std::cout << min_sum;
    return 0;
}