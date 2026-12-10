#include <stdio.h>

/* Array global (menempati segmen .data pada translasi MIPS) */
int nilai[20];
char huruf[20];       /* Huruf mutu: 'A', 'B', 'C', 'D', 'E' */
char punya_tanda[20]; /* 1 = punya '+' atau '-', 0 = tidak punya */
char tanda[20];       /* Karakter '+' atau '-' */

/* Empat fungsi abstraksi I/O (diterjemahkan menjadi syscall di MIPS) */
void print_int(int x) {
    printf("%d", x);
}

void print_str(const char *s) {
    printf("%s", s);
}

void print_char(char c) {
    putchar(c);
}

int read_int(void) {
    int x;
    if (scanf("%d", &x) != 1) {
        return 0;
    }
    return x;
}

/* 1. Menghitung rata-rata integer (pembagian bulat ke arah nol) */
int hitung_rata2(int n) {
    int i;
    int total = 0;

    if (n <= 0) {
        return 0;
    }

    for (i = 0; i < n; i++) {
        total = total + nilai[i];
    }

    return total / n;
}

/* 2. Konversi nilai (0..100) menjadi huruf mutu & tanda ('+' / '-') */
void konversi_huruf(int idx, int skor) {
    if (skor >= 85) {
        huruf[idx] = 'A';
        punya_tanda[idx] = 0;
        tanda[idx] = ' ';
    } else if (skor >= 80) {
        huruf[idx] = 'A';
        punya_tanda[idx] = 1;
        tanda[idx] = '-';
    } else if (skor >= 75) {
        huruf[idx] = 'B';
        punya_tanda[idx] = 1;
        tanda[idx] = '+';
    } else if (skor >= 70) {
        huruf[idx] = 'B';
        punya_tanda[idx] = 0;
        tanda[idx] = ' ';
    } else if (skor >= 65) {
        huruf[idx] = 'B';
        punya_tanda[idx] = 1;
        tanda[idx] = '-';
    } else if (skor >= 60) {
        huruf[idx] = 'C';
        punya_tanda[idx] = 1;
        tanda[idx] = '+';
    } else if (skor >= 55) {
        huruf[idx] = 'C';
        punya_tanda[idx] = 0;
        tanda[idx] = ' ';
    } else if (skor >= 40) {
        huruf[idx] = 'D';
        punya_tanda[idx] = 0;
        tanda[idx] = ' ';
    } else {
        huruf[idx] = 'E';
        punya_tanda[idx] = 0;
        tanda[idx] = ' ';
    }
}

/* 3. Mencari nilai maksimum secara rekursif pada rentang indeks [kiri..kanan] */
int cari_max(int kiri, int kanan) {
    int tengah;
    int max_kiri;
    int max_kanan;

    /* Basis rekursi: hanya ada 1 elemen */
    if (kiri == kanan) {
        return nilai[kiri];
    }

    tengah = kiri + (kanan - kiri) / 2;
    max_kiri = cari_max(kiri, tengah);
    max_kanan = cari_max(tengah + 1, kanan);

    if (max_kiri >= max_kanan) {
        return max_kiri;
    }
    return max_kanan;
}

/* 4. Memanggil hitung_rata2, cari_max, dan konversi_huruf lalu mencetak hasil */
void laporan(int n) {
    int i;
    int rata2;
    int maks;
    int min_val;

    rata2 = hitung_rata2(n);

    if (n <= 0) {
        maks = 0;
        min_val = 0;
    } else {
        maks = cari_max(0, n - 1);
        min_val = nilai[0];
        for (i = 1; i < n; i++) {
            if (nilai[i] < min_val) {
                min_val = nilai[i];
            }
        }
    }

    print_str("\n=== HASIL STATISTIK ===\n");
    print_str("Rata-rata : ");
    print_int(rata2);
    print_char('\n');

    print_str("Maksimum  : ");
    print_int(maks);
    print_char('\n');

    print_str("Minimum   : ");
    print_int(min_val);
    print_char('\n');

    print_str("Huruf Mutu:\n");
    for (i = 0; i < n; i++) {
        konversi_huruf(i, nilai[i]);

        print_int(i + 1);
        print_str(". Nilai ");
        print_int(nilai[i]);
        print_str(" -> ");
        print_char(huruf[i]);
        if (punya_tanda[i] != 0) {
            print_char(tanda[i]);
        }
        print_char('\n');
    }
}

int main(void) {
    int n;
    int i;

    print_str("Masukkan jumlah mahasiswa (0-20): ");
    n = read_int();

    if (n < 0) {
        n = 0;
    }
    if (n > 20) {
        n = 20;
    }

    i = 0;
    while (i < n) {
        print_str("Nilai mahasiswa ke-");
        print_int(i + 1);
        print_str(": ");
        nilai[i] = read_int();
        i = i + 1;
    }

    laporan(n);
    return 0;
}