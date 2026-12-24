int add3(int a, int b, int c) {
    volatile int t = a + b;
    return t + c;
}
long muladd(long a, long b) {
    long t = a * 3;
    return t + b;
}
