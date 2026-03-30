#include <stdio.h>
extern void prof_hit(const char* label);
int main() {
    long long i = 0;
    long long t0 = 0;
    long long t1 = 0;
    long long t10 = 0;
    long long t11 = 0;
    long long t2 = 0;
    long long t3 = 0;
    long long t4 = 0;
    long long t5 = 0;
    long long t6 = 0;
    long long t7 = 0;
    long long t8 = 0;
    long long t9 = 0;
    long long temp = 0;
    long long x = 0;
    long long y = 0;
    long long z = 0;
    t0 = 5;
    x = t0;
    t1 = 10;
    y = t1;
    t2 = 2;
    t3 = y * t2;
    t4 = x + t3;
    z = t4;
    printf("%lld\n", (long long)z);
    t5 = 0;
    i = t5;
    L0:
    prof_hit("L0");
    t6 = 3;
    t7 = i < t6;
    if (t7 == 0) goto L1;
    t8 = 2;
    t9 = i * t8;
    temp = t9;
    printf("%lld\n", (long long)temp);
    t10 = 1;
    t11 = i + t10;
    i = t11;
    goto L0;
    L1:
    prof_hit("L1");
    return 0;
}
