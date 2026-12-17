#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <limits.h>

#define MAXLEN 10000000

int main(void) {
    static char D[MAXLEN];
    if (scanf("%s", D) != 1) return 1;
    int n = (int)strlen(D);

    const char *S = "roygbv";
    int slen = 6;

    /* Part 1 */
    long p1 = 0;
    for (int idx = 0; idx < n; idx++) {
        p1++;
        while (S[p1 % slen] != D[idx]) p1++;
    }
    printf("%ld\n", p1);

    /* Part 2 */
    long C[256] = {0};
    for (int idx = 0; idx < n; idx++) C[(unsigned char)D[idx]]++;

    long i = 0;
    while (1) {
        int best_c = 0;
        long best_score = -1;
        for (int k = 0; k < 256; k++) {
            if (C[k] == 0) continue;
            long j = i + 1;
            long score = 1;
            while (S[j % slen] != (char)k) { j++; score++; }
            if (best_score < 0 || score > best_score) {
                best_score = score;
                best_c = k;
            }
        }
        if (best_c == 0) break;
        i += best_score;
        assert(C[best_c] > 0);
        C[best_c]--;
    }
    printf("%ld\n", i);

    return 0;
}

