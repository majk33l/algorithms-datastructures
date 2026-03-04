#include <iostream>
#include <vector>

//---- funkcja napewno działa dla MOD <= 1e9
inline void add_mod(int *a, const int b, const int mod) {
    *a += b;
    if (*a >= mod) *a -= mod;
}

int main(void)
{
    const int MOD = 1e9;

    //---- wczytaj stale
    int n,m,k_min,g;
    std::cin >> n >> m >> k_min >> g;
    // n-wierszy i m-kolumn
    std::vector<std::vector<bool>>is_grzyb(n,std::vector<bool>(m,false));

    //---- wczytaj rozmiesczenie grzybow
    for (int _ = 0; _ < g; ++_) {
        int a,b;
        std::cin >> a >> b;
        is_grzyb[a-1][b-1] = true;
    }

    std::vector<std::vector<int>>prev_dp_col(n,std::vector<int>(k_min+1));
    std::vector<std::vector<int>>curr_dp_col(n,std::vector<int>(k_min+1,0));
    std::vector<std::vector<int>>temp(n,std::vector<int>(k_min+1));

    //---- obliczamy pierwsza kolumne dp przed petla
    if (is_grzyb[0][0]) curr_dp_col[0][(k_min == 0 ? 0 : 1)] = 1;
    else curr_dp_col[0][0] = 1;

    for (int row = 1; row < n; ++row) {
        const int grzyb = is_grzyb[row][0] ? 1 : 0;
        
        for (int k = 0; k < k_min; ++k) {
            curr_dp_col[row][k + grzyb] += curr_dp_col[row-1][k];
        }
        curr_dp_col[row][k_min] += curr_dp_col[row-1][k_min];
    }

    for (int col = 1; col < m; ++col) {
        //przesuwamy kolumny dp
        std::swap(curr_dp_col, prev_dp_col);
        
        //przechodzimy "od gory do dolu" i zapisujemy wynik w curr_dp_col
        int grzyb = is_grzyb[0][col] ? 1 : 0;
        curr_dp_col[0][0] = 0;
        curr_dp_col[0][k_min] = 0;

        for (int k = 0; k < k_min; ++k) {
            curr_dp_col[0][k + grzyb] = prev_dp_col[0][k];
        }
        add_mod(&curr_dp_col[0][k_min], prev_dp_col[0][k_min], MOD);

        for (int row = 1; row < n; ++row) {
            grzyb = is_grzyb[row][col] ? 1 : 0;
            curr_dp_col[row][0] = 0;
            curr_dp_col[row][k_min] = 0;

            for (int k = 0; k < k_min; ++k) {
                curr_dp_col[row][k + grzyb] = prev_dp_col[row][k];
                add_mod(&curr_dp_col[row][k + grzyb], curr_dp_col[row-1][k], MOD);
            }
            add_mod(&curr_dp_col[row][k_min], prev_dp_col[row][k_min], MOD);
            add_mod(&curr_dp_col[row][k_min], curr_dp_col[row-1][k_min], MOD);
        }

        //przechodzimy "od dolu do gory" i zapisujemy wynik w temp
        //do curr_dp_col dodajemy tylko sciezki, ktore "przeszly z dolu"
        grzyb = is_grzyb[n-1][col] ? 1 : 0;
        temp[n-1][0] = 0;
        temp[n-1][k_min] = 0;

        for (int k = 0; k < k_min; ++k) {
            temp[n-1][k + grzyb] = prev_dp_col[n-1][k];
        }
        add_mod(&temp[n-1][k_min], prev_dp_col[n-1][k_min], MOD);

        for (int row = n-2; row >= 0; --row) {
            grzyb = is_grzyb[row][col] ? 1 : 0;
            temp[row][0] = 0;
            temp[row][k_min] = 0;

            for (int k = 0; k < k_min; ++k) {
                add_mod(&curr_dp_col[row][k + grzyb], temp[row+1][k], MOD);
                temp[row][k + grzyb] = temp[row+1][k];
                add_mod(&temp[row][k + grzyb], prev_dp_col[row][k], MOD);
            }
            add_mod(&curr_dp_col[row][k_min], temp[row+1][k_min], MOD);
            add_mod(&temp[row][k_min], temp[row+1][k_min], MOD);
            add_mod(&temp[row][k_min], prev_dp_col[row][k_min], MOD);
        }
    }

    std::cout << curr_dp_col[n-1][k_min];

    return 0;
}