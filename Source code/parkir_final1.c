#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>


#define MAKS 210 //batas kendaraan
#define NAMA_FILE "parkir.txt"
#define TARIF_MOTOR 2000
#define TARIF_MOBIL 5000
#define DENDA_HILANG 10000
#define USER_PETUGAS "admin"
#define SANDI_PETUGAS "parkir123"

typedef struct {
    char karcis[20];
    char plat[20];
    char jenis[10];
    long long waktuMasuk;
} Kendaraan;

Kendaraan data[MAKS];
int jumlah = 0;
int nomorKarcis = 1;

void clearScreen(){
    printf("\e[1;1H\e[2J");
}

void bacaTeks(const char pesan[], char teks[], int ukuran) {
    int sisa;

    printf("%s", pesan);
    /*mastiin inputnya bener, kalau ndak bakal null yaitu
    balik ke menu pilihan fiturnya*/
    if (fgets(teks, ukuran, stdin) == NULL) {
        // EOF menutup program, bukan kembali ke menu.
        printf("\nProgram ditutup.\n");
        exit(0);
    }

    /*kalau inputnya terlalu panjang akan dibuang
    biar muat di array, jadi ndak nganggu input selanjutnya*/ 
    if (strchr(teks, '\n') == NULL) {
        sisa = getchar();
        if (sisa != '\n' && sisa != EOF) {
            while (sisa != '\n' && sisa != EOF) {
                sisa = getchar();
            }
            printf("Input terlalu panjang.\n");
            teks[0] = '\0';
            return;
        }
    }

    /*fget itu bakal masukin karakter \n atau enter jadi ini buat mencegah
    itu masuk ke array nya*/
    teks[strcspn(teks, "\r\n")] = '\0';
}

long bacaAngka(const char pesan[]) {
    char teks[30];
    int i;

    bacaTeks(pesan, teks, sizeof(teks));
    if (teks[0] == '\0' || strlen(teks) > 9) return -1;

    for (i = 0; teks[i] != '\0'; i++) {
        if (!isdigit((unsigned char)teks[i])) return -1;
    }

    return strtol(teks, NULL, 10);
}

/*yes or no*/
int jawabYa(const char pesan[]) {
    char jawaban[10];

    bacaTeks(pesan, jawaban, sizeof(jawaban));

    return strcmp(jawaban, "y") == 0 || strcmp(jawaban, "Y") == 0;
}

/*menyeragamkan input berupa teks oleh pengguna*/
int rapikanTeks(char teks[]) {
    int i;
    int panjang = 0;
    
    //baca setiap karakter pada array
    for (i = 0; teks[i] != '\0'; i++) {
        //apakah alphanumeric? tidak spasi atau @ #
        if (isalnum((unsigned char)teks[i])) {
            //jika ya maka dijadikan huruf kecil jadi kapital
            teks[panjang] = toupper((unsigned char)teks[i]);
            panjang++;
            //lewati spasi dan simbol (ndak di masukin)
        } else if (teks[i] != ' ') {
            // Spasi dilewati, simbol selain spasi ditolak.
            return 0;
        }
    }

    teks[panjang] = '\0';

    return panjang > 0;
}

int platValid(const char plat[]) {
    int i = 0, depan = 0, angka = 0, belakang = 0;

    while (isalpha((unsigned char)plat[i])) { i++; depan++; }
    while (isdigit((unsigned char)plat[i])) { i++; angka++; }
    while (isalpha((unsigned char)plat[i])) { i++; belakang++; }

    return plat[i] == '\0' && depan >= 1 && depan <= 2 &&
           angka >= 1 && angka <= 4 && belakang <= 3;
}

int mintaPlat(const char pesan[], char plat[]) {
    char teks[100];

    printf("(ketik 0 untuk batal)\n");
    bacaTeks(pesan, teks, sizeof(teks));

    if (strcmp(teks, "0") == 0) {
        printf("Dibatalkan.\n");
        return 0;
    }

    if (!rapikanTeks(teks) || !platValid(teks)) {
        printf("Plat tidak valid. Contoh: N 1234 AB\n");
        return 0;
    }

    strcpy(plat, teks);
    return 1;
}

// Buat nyari pelat kendaraan 
int cariPlat(const char plat[]) {
    int i;

    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].plat, plat) == 0) {
            return i;
        }
    }

    return -1;
}

// Buat cari kode karcis cuy
int cariKarcis(const char karcis[]) {
    int i;

    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].karcis, karcis) == 0) {
            return i;
        }
    }

    return -1;
}

/*meminta nomor karcis, ngembaliin indeks kendaraan pada array data[]*/
int mintaKarcis(void) {
    char karcis[20];
    int posisi;

    bacaTeks("Nomor karcis (0 = batal): ", karcis, sizeof(karcis));
    if (strcmp(karcis, "0") == 0) {
        printf("Dibatalkan.\n");
        return -1;
    }
    if (!rapikanTeks(karcis)) {
        printf("Karcis tidak valid.\n");
        return -1;
    }
    posisi = cariKarcis(karcis);

    if (posisi == -1) {
        printf("Karcis tidak ditemukan.\n");
    }

    return posisi;
}

int simpanData(void) {
    FILE *file = fopen("parkir.tmp", "w");
    int i, berhasil;

    if (file == NULL) {
        printf("Data gagal disimpan ke file.\n");
        return 0;
    }

    berhasil = fprintf(file, "NEXT|%d\n", nomorKarcis) >= 0;

    for (i = 0; i < jumlah && berhasil; i++) {
        berhasil = fprintf(file, "%s|%s|%s|%lld\n", data[i].karcis, data[i].plat, data[i].jenis, data[i].waktuMasuk) >= 0;
    }

    if (fclose(file) != 0) berhasil = 0;
    if (berhasil) {
        remove(NAMA_FILE);
        if (rename("parkir.tmp", NAMA_FILE) == 0) return 1;
    } else {
        remove("parkir.tmp");
    }

    printf("Data gagal disimpan ke file.\n");
    return 0;
}

int bacaData(void) {
    FILE *file = fopen(NAMA_FILE, "r");
    char baris[100], ekstra;
    Kendaraan k;
    int id, berhasil;

    if (file == NULL) {
        return errno == ENOENT;
    }

    jumlah = 0;
    berhasil = fgets(baris, sizeof(baris), file) != NULL &&
        sscanf(baris, "NEXT|%d %c", &nomorKarcis, &ekstra) == 1 && nomorKarcis > 0;

    while (berhasil && fgets(baris, sizeof(baris), file) != NULL) {
        if (jumlah >= MAKS ||
            sscanf(baris, "%19[^|]|%19[^|]|%9[^|]|%lld %c", k.karcis, k.plat, k.jenis, &k.waktuMasuk, &ekstra) != 4 ||
            sscanf(k.karcis, "KRC%d%c", &id, &ekstra) != 1 || id < 1 || id >= nomorKarcis ||
            !rapikanTeks(k.plat) || strlen(k.plat) > 12 || k.waktuMasuk < 0 ||
            (strcmp(k.jenis, "Motor") != 0 && strcmp(k.jenis, "Mobil") != 0) ||
            cariPlat(k.plat) != -1 || cariKarcis(k.karcis) != -1) {
            berhasil = 0;
            break;
        }
        data[jumlah] = k;
        jumlah++;
    }

    if (ferror(file)) berhasil = 0;
    fclose(file);
    return berhasil;
}

void ubahWaktu(long long waktu, char teks[], int ukuran) {
    time_t detik = (time_t)waktu;

    struct tm *lokal = localtime(&detik);
    if (lokal == NULL || strftime(teks, ukuran, "%d-%m-%Y %H:%M", lokal) == 0) {
        snprintf(teks, ukuran, "Tidak tersedia");
    }
}

void tampilJudul(void) {
    printf("\n%-10s %-14s %-7s %s\n", "KARCIS", "PLAT", "JENIS", "WAKTU MASUK");
    printf("--------------------------------------------------\n");
}

void tampilKendaraan(Kendaraan k) {
    char masuk[30];

    ubahWaktu(k.waktuMasuk, masuk, sizeof(masuk));
    printf("%-10s %-14s %-7s %s\n", k.karcis, k.plat, k.jenis, masuk);
}

int pilihJenis(char jenis[]) {
    long pilihan;

    printf("1. Motor\n2. Mobil\n0. Batal\n");
    pilihan = bacaAngka("Jenis kendaraan: ");

    if (pilihan == 0) {
        printf("Dibatalkan.\n");
        return 0;
    } else if (pilihan == 1) {
        strcpy(jenis, "Motor");
    } else if (pilihan == 2) {
        strcpy(jenis, "Mobil");
    } else {
        printf("Jenis kendaraan tidak valid.\n");
        return 0;
    }

    return 1;
}

void kendaraanMasuk(void) {
    clearScreen();
    printf("=== KENDARAAN MASUK ===\n");
    Kendaraan k;

    if (jumlah >= MAKS) {
        printf("Parkiran penuh.\n");
        return;
    }

    if (!mintaPlat("Plat kendaraan: ", k.plat)) {
        return;
    }

    if (cariPlat(k.plat) != -1) {
        printf("Kendaraan ini masih tercatat di parkiran.\n");
        return;
    }

    if (!pilihJenis(k.jenis)) {
        return;
    }

    if (nomorKarcis >= 999999999) {
        printf("Nomor karcis habis.\n");
        return;
    }
    snprintf(k.karcis, sizeof(k.karcis), "KRC%04d", nomorKarcis);
    k.waktuMasuk = (long long)time(NULL);
    if (k.waktuMasuk < 0) {
        printf("Waktu sistem tidak valid.\n");
        return;
    }

    data[jumlah] = k;
    jumlah++;
    nomorKarcis++;
    if (!simpanData()) {
        jumlah--;
        nomorKarcis--;
        printf("Palang masuk tetap tertutup.\n");
        return;
    }

    printf("\n========== KARCIS PARKIR ==========");
    tampilJudul();
    tampilKendaraan(k);
    printf("Simpan karcisnya. Palang masuk terbuka.\n");
}

int bayar(long total, char metode[], long *kembalian) {
    int flashBisa = 1;
    long pilihan;
    long uang;

    while (1) {
        printf("\n1. Cash\n2. QRIS\n");

        if (flashBisa) {
            printf("3. Flash\n");
        }

        printf("0. Batal\n");
        pilihan = bacaAngka("Bayar pakai: ");

        if (pilihan == 0) {
            return 0;
        } else if (pilihan == 1) {
            uang = bacaAngka("Uang dibayar: Rp");

            if (uang == -1) {
                printf("Nominal tidak valid. Isi angka saja, contoh: 10000\n");
                continue;
            }

            if (uang >= total) {
                *kembalian = uang - total;
                strcpy(metode, "Cash");
                return 1;
            }

            printf("Uangnya kurang.\n");
        } else if (pilihan == 2) {
            if (jawabYa("Pembayaran QRIS berhasil? (y/n): ")) {
                strcpy(metode, "QRIS");
                return 1;
            }

            printf("QRIS gagal, coba lagi.\n");
        } else if (pilihan == 3 && flashBisa) {
            if (jawabYa("Kartu Flash terbaca dan saldonya cukup? (y/n): ")) {
                strcpy(metode, "Flash");
                return 1;
            }

            flashBisa = 0;
            printf("Flash gagal. Silakan pakai Cash atau QRIS.\n");
        } else {
            printf("Pilihan tidak valid.\n");
        }
    }
}

int buangData(int posisi) {
    int i;
    Kendaraan lama = data[posisi];

    for (i = posisi; i < jumlah - 1; i++) {
        data[i] = data[i + 1];
    }

    jumlah--;
    if (simpanData()) return 1;

    for (i = jumlah; i > posisi; i--) {
        data[i] = data[i - 1];
    }
    data[posisi] = lama;
    jumlah++;
    return 0;
}

void prosesKeluar(int posisi, long denda) {
    char metode[10];
    char masuk[30];
    char keluar[30];
    long long sekarang;
    long jam;
    long long durasi;
    long total;
    long kembalian = 0;
    Kendaraan k = data[posisi];

    sekarang = (long long)time(NULL);
    if (sekarang < k.waktuMasuk || sekarang < 0) {
        printf("Waktu sistem tidak valid.\n");
        return;
    }
    durasi = sekarang - k.waktuMasuk;
    if (durasi > (999999999L / TARIF_MOBIL) * 3600LL) {
        printf("Durasi parkir terlalu besar.\n");
        return;
    }
    jam = (long)(durasi / 3600);
    if (durasi % 3600 != 0) jam++;

    if (jam < 1) {
        jam = 1;
    }

    if (strcmp(k.jenis, "Motor") == 0) {
        total = jam * TARIF_MOTOR;
    } else {
        total = jam * TARIF_MOBIL;
    }

    total += denda;

    printf("Lama parkir: %ld jam\n", jam);
    if (denda > 0) printf("Denda      : Rp%ld\n", denda);
    printf("Total bayar: Rp%ld\n", total);

    if (!bayar(total, metode, &kembalian)) {
        printf("Pembayaran dibatalkan.\n");
        return;
    }

    while (!buangData(posisi)) {
        char ulang[20];
        printf("Pembayaran berhasil, tetapi data belum tersimpan. Jangan tagih ulang.\n");
        printf("Palang keluar tetap tertutup.\n");
        bacaTeks("Perbaiki akses file, lalu tekan Enter untuk mencoba lagi: ", ulang, sizeof(ulang));
    }

    ubahWaktu(k.waktuMasuk, masuk, sizeof(masuk));
    ubahWaktu(sekarang, keluar, sizeof(keluar));

    printf("\n========== STRUK PARKIR ==========\n");
    printf("Karcis     : %s\n", k.karcis);
    printf("Plat       : %s\n", k.plat);
    printf("Jenis      : %s\n", k.jenis);
    printf("Masuk      : %s\n", masuk);
    printf("Keluar     : %s\n", keluar);
    printf("Lama       : %ld jam\n", jam);
    if (denda > 0) printf("Denda      : Rp%ld\n", denda);
    printf("Total      : Rp%ld\n", total);
    printf("Pembayaran : %s\n", metode);

    if (strcmp(metode, "Cash") == 0) {
        printf("Kembalian  : Rp%ld\n", kembalian);
    }

    printf("Lunas. Palang keluar terbuka.\n");
}

void kendaraanKeluar(void) {
    clearScreen();
    printf("=== KENDARAAN KELUAR ===\n");

    char plat[20];
    int posisi;

    if (!mintaPlat("Plat kendaraan: ", plat)) return;

    posisi = mintaKarcis();
    if (posisi == -1) return;

    if (strcmp(data[posisi].plat, plat) != 0) {
        printf("Plat dan karcis tidak cocok. Palang tetap tertutup.\n");
        return;
    }

    prosesKeluar(posisi, 0);
}

void karcisHilang(void) {
    clearScreen();
    printf("=== KARCIS HILANG ===\n");

    char plat[20];
    int posisi;

    if (!mintaPlat("Plat kendaraan: ", plat)) return;

    posisi = cariPlat(plat);
    if (posisi == -1) {
        printf("Kendaraan tidak ditemukan.\n");
        return;
    }

    tampilJudul();
    tampilKendaraan(data[posisi]);

    if (!jawabYa("STNK sesuai dengan plat? (y/n): ")) {
        printf("Verifikasi gagal. Palang tetap tertutup.\n");
        return;
    }

    prosesKeluar(posisi, DENDA_HILANG);
}

void lihatData(void) {
    clearScreen();
    printf("=== DATA PARKIR ===\n");
    
    int i;

    if (jumlah == 0) {
        printf("Belum ada kendaraan yang parkir.\n");
        return;
    }

    tampilJudul();

    for (i = 0; i < jumlah; i++) {
        tampilKendaraan(data[i]);
    }

    printf("Total kendaraan: %d\n", jumlah);
}

void cariData(void) {
    clearScreen();
    printf("=== CARI DATA ===\n");

    char kunci[20];
    int i;
    int target = 0;

    bacaTeks("Cari plat atau nomor karcis: ", kunci, sizeof(kunci));

    if (!rapikanTeks(kunci)) {
        printf("Kata kunci tidak valid.\n");
        return;
    }

    // Cari plat atau karcis dengan kata kunci (Fahcry).
    for (i = 0; i < jumlah; i++) {
        if (strstr(data[i].plat, kunci) != NULL || strstr(data[i].karcis, kunci) != NULL) {
            if (target == 0) {
                tampilJudul();
            }

            tampilKendaraan(data[i]);
            target++;
        }
    }

    if (target == 0) {
        printf("Data tidak ditemukan.\n");
    }
}

void urutkanData(void) {
    // Case 5: Urutkan daftar kendaraan untuk ditampilkan.
    clearScreen();
    printf("=== URUTKAN DATA ===\n");

    Kendaraan salinan[MAKS];
    Kendaraan sementara;
    long pilihan;
    int i;
    int j;
    int tukar;

    if (jumlah == 0) {
        printf("Data masih kosong.\n");
        return;
    }

    printf("1. Waktu masuk\n2. Plat\n");
    pilihan = bacaAngka("Urutkan berdasarkan: ");

    if (pilihan != 1 && pilihan != 2){
        printf("Pilihan tidak valid.\n");
        return;
    }

    printf("1. Ascending (terlama / A-Z)\n2. Descending (terbaru / Z-A)\n");
    long arah = bacaAngka("Arah urutan: ");

    if (arah != 1 && arah != 2) {
        printf("Pilihan tidak valid.\n");
        return;
    }

    // Salin data agar urutan data asli tetap sama.
    for (i = 0; i < jumlah; i++){
        salinan[i] = data[i];
    }

    // Bubble sort membandingkan dua kendaraan yang bersebelahan.
    // Setelah setiap putaran, posisi paling kanan yang diperiksa sudah terurut.
    // ini Buuble sort
    for (i = jumlah - 1; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (pilihan == 1) {
                tukar = salinan[j].waktuMasuk > salinan[j + 1].waktuMasuk;
            } else {
                // Hasil strcmp positif jika plat kiri seharusnya di kanan.
                tukar = strcmp(salinan[j].plat, salinan[j + 1].plat) > 0;
            }

            // Untuk descending, bandingkan terbalik.
            if (arah == 2) {
                if (pilihan == 1) {
                    tukar = salinan[j].waktuMasuk < salinan[j + 1].waktuMasuk;
                } else {
                    tukar = strcmp(salinan[j].plat, salinan[j + 1].plat) < 0;
                }
            }

            if (tukar) {
                sementara = salinan[j];
                salinan[j] = salinan[j + 1];
                salinan[j + 1] = sementara;
            }
        }
    }

    tampilJudul();

    for (i = 0; i < jumlah; i++) {
        tampilKendaraan(salinan[i]);
    }
}

int tampilSemua(void) {
    int i;

    if (jumlah == 0) {
        printf("Belum ada kendaraan yang parkir.\n");
        return 0;
    }

    tampilJudul();
    for (i = 0; i < jumlah; i++) {
        tampilKendaraan(data[i]);
    }
    printf("\n");
    return 1;
}

void editData(void) {
    clearScreen();
    printf("=== EDIT DATA ===\n");

    Kendaraan lama, baru;
    char karcis[20];
    int posisi = -1, i;

    if (!tampilSemua()) return;

    bacaTeks("Nomor karcis (0 = batal): ", karcis, sizeof(karcis));
    if (strcmp(karcis, "0") == 0) {
        printf("Dibatalkan.\n");
        return;
    }
    if (!rapikanTeks(karcis)) {
        printf("Karcis tidak valid.\n");
        return;
    }

    // Cari nomor karcis dengan strcmp (Fahcry).
    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].karcis, karcis) == 0) {
            posisi = i;
            break;
        }
    }
    if (posisi == -1) {
        printf("Karcis tidak ditemukan.\n");
        return;
    }

    lama = data[posisi];
    baru = lama;
    tampilJudul();
    tampilKendaraan(baru);

    if (!mintaPlat("Plat baru: ", baru.plat)) return;

    for (i = 0; i < jumlah; i++) {
        if (i != posisi && strcmp(data[i].plat, baru.plat) == 0) {
            printf("Plat itu sudah dipakai data lain.\n");
            return;
        }
    }

    if (!pilihJenis(baru.jenis)) return;

    data[posisi] = baru;
    if (!simpanData()) {
        data[posisi] = lama;
        printf("Perubahan dibatalkan.\n");
        return;
    }
    printf("Data berhasil diubah.\n");
}

void hapusData(void) {
    // Case 7: Cari kendaraan dari nomor karcis.
    clearScreen();
    printf("=== HAPUS DATA ===\n");

    if (!tampilSemua()) return;

    int posisi = mintaKarcis();

    if (posisi == -1) {
        return;
    }

    // Tampilkan kendaraan supaya petugas ndak salah ngapus.
    tampilJudul();
    tampilKendaraan(data[posisi]);

    // Pesan konfirmasi
    if (!jawabYa("Yakin mau dihapus? (y/n): ")) {
        printf("Batal dihapus.\n");
        return;
    }

    // buangData menggeser data berikutnya ke kiri, lalu menyimpan daftar.
    if (buangData(posisi)) {
        printf("Data berhasil dihapus.\n");
    } else {
        printf("Penghapusan dibatalkan.\n");
    }
}

void tampilMenu(void) {
    printf("\n========================================\n");
    printf("         MARKET PARKING SYSTEM\n");
    printf("========================================\n");
    printf("1. Kendaraan masuk\n");
    printf("2. Kendaraan keluar\n");
    printf("3. Lihat data parkir\n");
    printf("4. Cari data parkir\n");
    printf("5. Urutkan data parkir\n");
    printf("6. Edit data parkir\n");
    printf("7. Hapus data salah\n");
    printf("8. Karcis hilang\n");
    printf("0. Keluar\n");
}

void jeda(void) {
    char buang[10];
    bacaTeks("\nTekan enter untuk kembali ke menu...", buang, sizeof(buang));
}

int login(void) {
    char user[30], sandi[30];
    int coba;

    clearScreen();

    for (coba = 3; coba > 0; coba--) {
        printf("\n=== LOGIN PETUGAS ===\n");
        bacaTeks("Username: ", user, sizeof(user));
        bacaTeks("Password: ", sandi, sizeof(sandi));

        if (strcmp(user, USER_PETUGAS) == 0 && strcmp(sandi, SANDI_PETUGAS) == 0) {
            return 1;
        }
        printf("Username atau password salah. Sisa percobaan: %d\n", coba - 1);
    }

    return 0;
}

int main(void) {
    long pilihan;

    if (!bacaData()) {
        printf("File parkir.txt tidak valid atau melebihi kapasitas. Data tidak diubah.\n");
        return 1;
    }

    if (!login()) {
        printf("Login gagal. Program ditutup.\n");
        return 1;
    }

    do {
        clearScreen();
        tampilMenu();
        pilihan = bacaAngka("Pilihan: ");

        switch (pilihan) {
            case 1:
                kendaraanMasuk(); 
                break;
            case 2:
                kendaraanKeluar();
                break;
            case 3:
                lihatData(); // hilmi
                break;
            case 4:
                cariData();
                break;
            case 5:
                urutkanData();
                break;
            case 6:
                editData();
                break;
            case 7:
                hapusData();
                break;
            case 8:
                karcisHilang();
                break;
            case 0:
                printf("Terima kasih.\n");
                break;
            default:
                printf("Pilihan tidak valid.\n");
        }

        if (pilihan != 0) jeda();
    } while (pilihan != 0);

    return 0;
}