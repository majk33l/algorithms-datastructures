#include <stdio.h>
#include <stdlib.h>

int min(int a, int b) {
    return a < b ? a : b;
}

void obliczMinDP(long long **dp, int ai, int k, int i) {
    long long m0 = dp[i - 1][0];
    long long m1 = dp[i - 1][1];

    int range = min(i,k);

    for (int j = 2; j <= range; ++j) {
        m0 = dp[i - j][0] < m0 ? dp[i - j][0] : m0; 
        m1 = dp[i - j][1] < m1 ? dp[i - j][1] : m1;
    }

    if (range + 1 <= i) {
        m1 = dp[i - (range + 1)][0] < m1 ? dp[i - (range + 1)][0] : m1;
    }

    dp[i][0] = ai + m0;
    dp[i][1] = ai + m1;
}

int main(void) {
    int n,k;
    scanf("%d %d", &n, &k);
    
    int a[n];
    long long suma = 0;
    
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a[i]);
        suma += a[i];
    }

    long long **dp = malloc(sizeof(long long *) * (n + 2));
    for (int i = 0; i <= n + 1; ++i) dp[i] = malloc(sizeof(long long) * 2);
    
    for (int i = 1; i <= n; ++i) {
        obliczMinDP(dp, a[i - 1], k, i);
    }

    obliczMinDP(dp, 0, k, n + 1);

    printf("%lli", suma - dp[n + 1][1]);

    return 0; 
}