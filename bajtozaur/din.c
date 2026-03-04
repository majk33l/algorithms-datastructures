#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define D_RANGE 9

#define LSKOKI 2
#define SKOK 0
#define KOSZT 1

const int SKOKI[][2] = {
    {5, 5},
    {10, 90}
};

typedef struct trap_list {
    int idx;
    int len;
    struct trap_list *next;
} tlist;

tlist *read_traps(int n, int m) {
    tlist *traps = NULL;
    tlist *curr = NULL;

    int x;
    int last_x = -2;

    for (int i = 0; i < m; ++i) {
        scanf("%d", &x);

        if (x - last_x != 1) {
            tlist *node = malloc(sizeof(tlist));
            node -> idx = x;
            node -> len = 1;
            node -> next = NULL;

            if (!traps) traps = node;
            else curr->next = node;

            curr = node;
        } else curr->len++;

        last_x = x;
    }

    // sztuczna pulapka za pozycja n
    tlist *end_node = malloc(sizeof(tlist));
    end_node->idx = n + 1;
    end_node->len = 1;
    end_node->next = NULL;

    if (!traps)
        traps = end_node;
    else
        curr -> next = end_node;

    return traps;
}

void free_tlist(tlist *traps) {
    tlist *curr = traps;
    
    while (curr != NULL) {
        tlist *next = curr->next;
        free(curr);
        curr = next;
    }
}

int min_additional_cost(tlist *traps) {

    int *dpc = malloc(sizeof(int) * D_RANGE);
    int *dpp = malloc(sizeof(int) * D_RANGE);

    //obecna pułapka
    tlist *trap_c = traps;
    //poprzednia pułapka
    tlist *trap_p;
    //tymczasowa zeminna do zamiany dpc i dpp
    int *temp;

    //uzupełniam dane przed pierwsza pułapka (dpc dla trap_c)
    const int trap_c_idx = trap_c->idx;
    for (int i = 0; i < D_RANGE; ++i) {
        int idx_c = (trap_c_idx) - D_RANGE + i;
        if (idx_c < 0) dpc[i] = INT_MAX;
        else dpc[i] = 0;
    }

    temp = dpp;
    dpp = dpc;
    dpc = temp;

    trap_p = trap_c;
    trap_c = trap_c -> next;

    while (trap_c) {
        const int trap_p_idx = trap_p->idx;
        const int trap_p_len = trap_p->len;
        const int trap_p_end = trap_p_idx + trap_p_len - 1;
        const int trap_c_idx = trap_c->idx;

        for (int i = 0; i < D_RANGE; ++i) {
            int idx_c = trap_c_idx - D_RANGE + i;
            
            if (idx_c < trap_p_idx) dpc[i] = dpp[D_RANGE - (trap_p_idx - idx_c)];
            else if (idx_c < trap_p_idx + trap_p_len) dpc[i] = INT_MAX;
            else {
                int best = INT_MAX;
                
                for (int s = 0; s < LSKOKI; ++s) {   
                    const int jump_len = SKOKI[s][SKOK];
                    const int jump_cost = SKOKI[s][KOSZT];
                    
                    for (int k = 0; k < D_RANGE; ++k) {
                        int idx_p = trap_p_idx - D_RANGE + k;
                        
                        if ((dpp[k] != INT_MAX) &&
                            (trap_p_idx + trap_p_len <= idx_p + jump_len) &&
                            (idx_p + jump_len <= idx_c)) {   
                            //bierzemy wartosc min.
                            int best_cand = dpp[k] + jump_cost;
                            if (best < best_cand) best = best_cand;
                        }
                    }
                }
                dpc[i] = best;
            }
        }

        temp = dpp;
        dpp = dpc;
        dpc = temp;

        trap_p = trap_c;
        trap_c = trap_c -> next;
    }

    int result = dpp[D_RANGE - 1] == INT_MAX ? -1 : dpp[D_RANGE -1];

    free(dpp);
    free(dpc);

    return result;
}

int main(void) {
    int n,m;
    scanf("%d %d", &n, &m);

    tlist *traps = read_traps(n, m);
    
    int dodatkowy_koszt = min_additional_cost(traps);

    if (dodatkowy_koszt == -1) printf("%d\n", -1);
    else printf("%d\n", n + dodatkowy_koszt);

    free_tlist(traps);

    return 0;
}