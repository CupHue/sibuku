#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define MAX_BUKU 10000
#define FILE_DATA "buku.data"

struct Buku {
    int id;
    char judul[100];
    char penulis[100];
    char sinopsis[100];
    int tahun;
    int rating; // 1 - 10
    char ebooklink[500];
    char genre[50];
};

struct Buku daftar[MAX_BUKU];
int jumlah = 0;

/* ---------- Tampilan & input dasar ---------- */

// clear screen di terminal tidak kompatibel di device, sehingga pake newline buat simulasiin clear screen
void clearscreen() {
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
}
void heading() {
    clearscreen();
    printf(" ___ ___ ___ ___ _ _ ___ \n");
    printf("| . | -_|  _| . | | |_ -|\n");
    printf("|  _|___|_| |  _|___|___|\n");
    printf("|_|         |_|          \n");
    printf("   SISTEM PERPUSTAKAAN\n");
    printf("==========================\n");
}

float clamp(float x, float min, float max) {
    if (x < min) return min;
    if (x > max) return max;
    return x;
}

void tunggu() {
    char tmp[16];
    printf("\nPencet 'ENTER' untuk melanjutkan...");
    fgets(tmp, sizeof(tmp), stdin);
}

// baca satu baris, buang '\n'
void bacaTeks(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (!fgets(buf, size, stdin)) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

// baca teks wajib (tidak boleh kosong)
void bacaWajib(const char *prompt, char *buf, int size) {
    do {
        bacaTeks(prompt, buf, size);
        if (buf[0] == '\0') printf("  Tidak boleh kosong!\n");
    } while (buf[0] == '\0');
}

// baca angka dalam rentang [min, max]
int bacaInt(const char *prompt, int min, int max) {
    char buf[32];
    int n;
    while (1) {
        bacaTeks(prompt, buf, sizeof(buf));
        if (sscanf(buf, "%d", &n) == 1 && n >= min && n <= max) return n;
        printf("  Masukkan angka %d - %d!\n", min, max);
    }
}

/* ---------- File ---------- */

void simpan() {
    FILE *f = fopen(FILE_DATA, "w");
    if (!f) {
        printf("Gagal menyimpan file!\n");
        return;
    }
    fprintf(f, "%d\n", jumlah);
    for (int i = 0; i < jumlah; i++) {
        struct Buku *b = &daftar[i];
        fprintf(f, "%d\n%s\n%s\n%s\n%d\n%d\n%s\n%s\n",
                b->id, b->judul, b->penulis, b->sinopsis,
                b->tahun, b->rating, b->ebooklink, b->genre);
    }
    fclose(f);
}

int bacaBaris(FILE *f, char *buf, int size) {
    if (!fgets(buf, size, f)) return 0;
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

void muat() {
    FILE *f = fopen(FILE_DATA, "r");
    char buf[600];
    jumlah = 0;
    if (!f) return;
    if (!bacaBaris(f, buf, sizeof(buf))) { fclose(f); return; }
    int n = atoi(buf);
    if (n > MAX_BUKU) n = MAX_BUKU;
    for (int i = 0; i < n; i++) {
        struct Buku *b = &daftar[jumlah];
        if (!bacaBaris(f, buf, sizeof(buf))) break;
        b->id = atoi(buf);
        if (!bacaBaris(f, b->judul, sizeof(b->judul))) break;
        if (!bacaBaris(f, b->penulis, sizeof(b->penulis))) break;
        if (!bacaBaris(f, b->sinopsis, sizeof(b->sinopsis))) break;
        if (!bacaBaris(f, buf, sizeof(buf))) break;
        b->tahun = atoi(buf);
        if (!bacaBaris(f, buf, sizeof(buf))) break;
        b->rating = clamp(atoi(buf), 1, 10);
        if (!bacaBaris(f, b->ebooklink, sizeof(b->ebooklink))) break;
        if (!bacaBaris(f, b->genre, sizeof(b->genre))) break;
        jumlah++;
    }
    fclose(f);
}

/* ---------- Helper data ---------- */

int cariIndex(int id) {
    for (int i = 0; i < jumlah; i++)
        if (daftar[i].id == id) return i;
    return -1;
}

int idBaru() {
    int maks = 0;
    for (int i = 0; i < jumlah; i++)
        if (daftar[i].id > maks) maks = daftar[i].id;
    return maks + 1;
}

void tampilDetail(struct Buku *b) {
    printf("ID        : %d\n", b->id);
    printf("Judul     : %s\n", b->judul);
    printf("Penulis   : %s\n", b->penulis);
    printf("Genre     : %s\n", b->genre);
    printf("Tahun     : %d\n", b->tahun);
    printf("Rating    : %d/10\n", b->rating);
    printf("Sinopsis  : %s\n", b->sinopsis[0] ? b->sinopsis : "-");
    printf("Ebook     : %s\n", b->ebooklink[0] ? b->ebooklink : "-");
}

void listBuku() {
    for (int i = 0; i < jumlah; i++) {
        printf("[%d] %s - %s (%d)\n",
               daftar[i].id,
               daftar[i].judul,
               daftar[i].penulis,
               daftar[i].tahun);
    }
}

/* ---------- Menu ---------- */

void tambahBuku() {
    heading();
    printf("TAMBAH BUKU\n\n");
    if (jumlah >= MAX_BUKU) {
        printf("Perpustakaan penuh (maks %d buku)!\n", MAX_BUKU);
        tunggu();
        return;
    }
    struct Buku *b = &daftar[jumlah];
    b->id = idBaru();
    printf("ID otomatis: %d\n", b->id);
    bacaWajib("Judul                    : ", b->judul, sizeof(b->judul));
    bacaWajib("Penulis                  : ", b->penulis, sizeof(b->penulis));
    bacaWajib("Genre                    : ", b->genre, sizeof(b->genre));
    b->tahun  = bacaInt("Tahun                    : ", 0, 9999);
    b->rating = bacaInt("Rating (1-10)            : ", 1, 10);
    bacaTeks("Sinopsis (opsional)       : ", b->sinopsis, sizeof(b->sinopsis));
    bacaTeks("Link ebook (opsional)     : ", b->ebooklink, sizeof(b->ebooklink));
    jumlah++;
    simpan();
    printf("\nBuku berhasil ditambahkan!\n");
    tunggu();
}

void editTeks(const char *label, char *tujuan, int size) {
    char buf[600];
    printf("%s [%s]: ", label, tujuan[0] ? tujuan : "-");

    if (!fgets(buf, sizeof(buf), stdin)) {
        return;
    }

    buf[strcspn(buf, "\n")] = '\0';

    if (buf[0] == '\0') {
        return;
    }

    strncpy(tujuan, buf, size - 1);
    tujuan[size - 1] = '\0';
}

int editInt(const char *label, int lama, int min, int max) {
    char buf[32];
    int n;
    while (1) {
        printf("%s [%d]: ", label, lama);
        if (!fgets(buf, sizeof(buf), stdin)) return lama;
        buf[strcspn(buf, "\n")] = '\0';
        if (buf[0] == '\0') return lama;
        if (sscanf(buf, "%d", &n) == 1 && n >= min && n <= max) return n;
        printf("  Masukkan angka %d - %d!\n", min, max);
    }
}

void editBuku() {
    heading();
    printf("EDIT BUKU\n\n");

    listBuku();

    int id = bacaInt("\nMasukkan ID buku (0 = batal): ", 0, 2000000000);
    if (id == 0) return;
    int idx = cariIndex(id);
    if (idx < 0) {
        printf("Buku dengan ID %d tidak ditemukan!\n", id);
        tunggu();
        return;
    }
    struct Buku *b = &daftar[idx];
    printf("\ninput 'ENTER' = data tidak diubah \n\n");
    editTeks("Judul    ", b->judul, sizeof(b->judul));
    editTeks("Penulis  ", b->penulis, sizeof(b->penulis));
    editTeks("Genre    ", b->genre, sizeof(b->genre));
    b->tahun  = editInt("Tahun    ", b->tahun, 0, 9999);
    b->rating = editInt("Rating   ", b->rating, 1, 10);
    editTeks("Sinopsis ", b->sinopsis, sizeof(b->sinopsis));
    editTeks("Ebook    ", b->ebooklink, sizeof(b->ebooklink));
    simpan();
    printf("\nBuku berhasil diedit!\n");
    tunggu();
}

void hapusBuku() {
    heading();
    printf("HAPUS BUKU\n\n");

    listBuku();

    int id = bacaInt("\nMasukkan ID buku (0 = batal): ", 0, 2000000000);
    if (id == 0) return;
    int idx = cariIndex(id);
    if (idx < 0) {
        printf("Buku dengan ID %d tidak ditemukan!\n", id);
        tunggu();
        return;
    }
    printf("\n");
    tampilDetail(&daftar[idx]);
    char yn[8];
    bacaTeks("\nYakin hapus? (y/n): ", yn, sizeof(yn));
    if (yn[0] == 'y' || yn[0] == 'Y') {
        for (int i = idx; i < jumlah - 1; i++) daftar[i] = daftar[i + 1];
        jumlah--;
        simpan();
        printf("Buku berhasil dihapus!\n");
    } else {
        printf("Dibatalkan.\n");
    }
    tunggu();
}

void lihatDetail() {
    heading();
    printf("DETAIL BUKU\n\n");

    listBuku();

    int id = bacaInt("\nMasukkan ID buku (0 = batal): ", 0, 2000000000);
    
    if (id == 0) return;
    int idx = cariIndex(id);
    printf("\n");
    if (idx < 0) printf("Buku dengan ID %d tidak ditemukan!\n", id);
    else tampilDetail(&daftar[idx]);
    tunggu();
    lihatDetail();
}

void lihatPerGenre() {
    // kumpulkan genre unik
    static char genres[MAX_BUKU][50];
    static int hitung[MAX_BUKU];
    int jg = 0;
    for (int i = 0; i < jumlah; i++) {
        int ada = -1;
        for (int j = 0; j < jg; j++)
            if (strcasecmp(genres[j], daftar[i].genre) == 0) { ada = j; break; }
        if (ada >= 0) hitung[ada]++;
        else {
            strcpy(genres[jg], daftar[i].genre);
            hitung[jg++] = 1;
        }
    }

    heading();
    printf("LIHAT BUKU PER GENRE\n\n");
    if (jg == 0) {
        printf("Belum ada buku.\n");
        tunggu();
        return;
    }
    for (int j = 0; j < jg; j++)
        printf("%d. %s (%d buku)\n", j + 1, genres[j], hitung[j]);
    int pilih = bacaInt("\nPilih genre (0 = kembali): ", 0, jg);
    if (pilih == 0) return;
    char *genre = genres[pilih - 1];

    while (1) {
        heading();
        printf("GENRE: %s\n\n", genre);
        for (int i = 0; i < jumlah; i++)
            if (strcasecmp(daftar[i].genre, genre) == 0)
                printf("[%d] %s - %s (%d)\n", daftar[i].id, daftar[i].judul,
                       daftar[i].penulis, daftar[i].tahun);
        int id = bacaInt("\nPilih ID buku (0 = kembali): ", 0, 2000000000);
        if (id == 0) return;
        int idx = cariIndex(id);
        printf("\n");
        if (idx < 0 || strcasecmp(daftar[idx].genre, genre) != 0)
            printf("ID %d tidak ada di genre ini!\n", id);
        else
            tampilDetail(&daftar[idx]);
        tunggu();
    }
}

int main() {
    muat();
    int pilih;
    do {
        heading();
        printf("Total buku: %d\n\n", jumlah);
        printf("1. Tambah buku\n");
        printf("2. Edit buku\n");
        printf("3. Hapus buku\n");
        printf("4. Lihat detail buku (by ID)\n");
        printf("5. Lihat semua buku (by genre)\n");
        printf("0. Keluar\n\n");
        pilih = bacaInt("Pilih menu: ", 0, 5);
        switch (pilih) {
            case 1: tambahBuku(); break;
            case 2: editBuku(); break;
            case 3: hapusBuku(); break;
            case 4: lihatDetail(); break;
            case 5: lihatPerGenre(); break;
        }
    } while (pilih != 0);
    printf("Sampai jumpa!\n");
    return 0;
}