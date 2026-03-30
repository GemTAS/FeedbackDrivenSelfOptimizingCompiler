#include <stdio.h>
extern void prof_hit(const char* label);
int main() {
    long long N = 0;
    long long a = 0;
    long long t0 = 0;
    long long t1 = 0;
    long long t2 = 0;
    long long t3 = 0;
    long long t4 = 0;
    t0 = 10;
    N = t0;
    t1 = 0;
    a = t1;
    L0:
    prof_hit("L0");
    t2 = a < N;
    if (t2 == 0) goto L1;
    t3 = 1;
    t4 = a + t3;
    a = t4;
    goto L0;
    L1:
    prof_hit("L1");
    printf("%lld\n", (long long)a);
    return 0;
}
