


int first_one_position(unsigned int n) {
    if (n == 0) return -1;

    // Таблица Де Брёйна
    static const int MultiplyDeBruijnBitPosition[32] = {
        0, 1, 28, 2, 29, 14, 24, 3, 30, 22, 20, 15, 25, 17, 4, 8,
        31, 27, 13, 23, 21, 19, 16, 7, 26, 12, 18, 6, 11, 5, 10, 9
    };

    // Изолируем младший установленный бит
    unsigned int lsb = n & -n;

    // Используем хеширование Де Брёйна
    return MultiplyDeBruijnBitPosition[(lsb * 0x077CB531U) >> 27];
}
