#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILE_CSV "data_tamu.csv"
#define BATAS_JAM 24
typedef struct {
    char nama[20];
    char blokTujuan[8];
    char plat[11];
    char jamMasuk[20];
    char jamKeluar[20];
    int status;
} Tamu;

Tamu *daftar = NULL;
int jumlah = 0;
int kapasitas = 0;

int siapkanSlot() {
    if(jumlah < kapasitas) return 1;

    int baru = (kapasitas == 0) ? 4 : kapasitas * 2;
    Tamu *tmp = realloc(daftar, baru * sizeof(Tamu));
    if(tmp == NULL) {
        printf("Memori habis, tamu tidak bisa ditambah.\n");
        return 0;
    }
    daftar = tmp;
    kapasitas = baru;
    return 1;
}

void tambahTamu(char *nama, char *blok, char *plat, char *jam) {
    if(!siapkanSlot()) return;

    strcpy(daftar[jumlah].nama, nama);
    strcpy(daftar[jumlah].blokTujuan, blok);
    strcpy(daftar[jumlah].plat, plat);
    strcpy(daftar[jumlah].jamMasuk, jam);
    strcpy(daftar[jumlah].jamKeluar, "-");
    daftar[jumlah].status = 0;
    jumlah++;
}

time_t keDetik(char *teks) {
    struct tm w;
    memset(&w, 0, sizeof(w));
    if (sscanf(teks, "%d-%d-%d %d:%d:%d", &w.tm_year, &w.tm_mon, &w.tm_mday,
               &w.tm_hour, &w.tm_min, &w.tm_sec) != 6) return -1;
    w.tm_year -= 1900;   /* tm_year dihitung sejak 1900 */
    w.tm_mon -= 1;       /* tm_mon mulai dari 0 */
    w.tm_isdst = -1;
    return mktime(&w);
}

int lamaDiDalam(int i) {
    if (daftar[i].status != 0) return -1;
    time_t masuk = keDetik(daftar[i].jamMasuk);
    if (masuk == -1) return -1;
    return (int)(difftime(time(NULL), masuk) / 3600);
}

void tampilkanTamu() {
    if (jumlah == 0)
    {
        printf("Belum ada data tamu.\n");
        return;
    }for(int i = 0; i < jumlah; i++){
        printf("%d. %s | Blok %s | Plat %s | Masuk %s | Keluar %s | Status %s\n",
            i+1,daftar[i].nama, daftar[i].blokTujuan, daftar[i].plat, daftar[i].jamMasuk, daftar[i].jamKeluar, daftar[i].status == 0? "Di dalam" : "Sudah keluar");
        if (lamaDiDalam(i) >= BATAS_JAM) {
            printf("   !!! PERINGATAN: sudah %d jam di dalam !!!\n", lamaDiDalam(i));
        }
    }  
}

void bacaTeks(char *pertanyaan, char *tujuan, int ukuran) {
    do {
        printf("%s", pertanyaan);
        fgets(tujuan, ukuran, stdin);
        if (strchr(tujuan, '\n') == NULL) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
        tujuan[strcspn(tujuan, "\n")] = '\0';
        if (strlen(tujuan) == 0) printf("Tidak boleh kosong.\n");
    }while (strlen(tujuan) == 0);   
}

void waktuSekarang(char *hasil) {
    time_t t = time(NULL);
    struct tm *w = localtime(&t);
    strftime(hasil, 20, "%Y-%m-%d %H:%M:%S", w);
}

void simpanData() {
    FILE *f = fopen(FILE_CSV, "w");
    if (f == NULL) {
        printf("Gagal menyimpan file.\n");
        return;
    }
    fprintf(f, "Nama;Blok;Plat;Jam Masuk;Jam Keluar;Status\n");
    for (int i =0; i < jumlah ; i++) {
        fprintf(f, "%s;%s;%s;%s;%s;%d\n",
                daftar[i].nama, daftar[i]. blokTujuan, daftar[i].plat,
                daftar[i].jamMasuk, daftar[i].jamKeluar, daftar[i].status);
    }
    fclose(f);
}

void muatData() {
    FILE *f = fopen(FILE_CSV, "r");
    char baris[200];

    if (f == NULL) return;
    fgets(baris, sizeof(baris), f);

    while (fgets(baris, sizeof(baris), f) != NULL) {
        baris[strcspn(baris, "\r\n")] = '\0';

        char *nama  = strtok(baris, ";");
        char *blok  = strtok(NULL, ";");
        char *plat  = strtok(NULL, ";");
        char *masuk = strtok(NULL, ";");
        char *keluar = strtok(NULL, ";");
        char *status =strtok(NULL, ";");
        if (nama && blok && plat && masuk && keluar && status) {
            tambahTamu(nama, blok, plat, masuk);
            strcpy(daftar[jumlah - 1].jamKeluar, keluar);
            daftar[jumlah - 1].status = atoi(status);

        }
    }
    fclose(f);
}

void inputTamu() {
    char nama[20], blok [8], plat [11], jam [20];

    bacaTeks("Nama: ", nama, sizeof(nama));
    bacaTeks("Blok tujuan (contoh A12): ", blok, sizeof(blok));
    bacaTeks("Plat (isi - kalau tidak ada): ", plat, sizeof(plat));
    waktuSekarang(jam);
    printf("Jam masuk tercatat otomatis: %s\n", jam);

    tambahTamu(nama, blok, plat, jam);
    simpanData();
    printf("Tamu berhasil ditambah.\n");
}

int bacaAngka(char *pertanyaan) {
    char buf[20];
    int n = -1;
    printf("%s", pertanyaan);
    if (fgets(buf, sizeof(buf), stdin) == NULL) return -1;
    sscanf(buf, "%d", &n);
    return n;
}

void catatKeluar() {
    if (jumlah == 0) {
    printf("Belum ada data tamu.\n");
    return;
    }
    tampilkanTamu();
    int nomor = bacaAngka("Nomor tamu yang keluar: ");

    if (nomor < 1 || nomor > jumlah) {
        printf("Nomor tidak valid.\n");
        return;
    }
    if (daftar[nomor - 1].status == 1) {
        printf("Tamu ini sudah keluar.\n");
        return;
    }
    waktuSekarang(daftar[nomor - 1].jamKeluar);
    daftar[nomor - 1].status = 1;
    simpanData();
    printf("Jam keluar tercatat otomatis: %s\n", daftar[nomor -1].jamKeluar);
}

void urutkanTamu() {
    if (jumlah == 0) {
        printf("Belum ada data tamu.\n");
        return;
    }
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            int tukar = 0;
            if (daftar[j].status > daftar[j + 1].status) {
                tukar = 1;
            } else if (daftar[j].status == daftar[j + 1].status &&
                       strcmp(daftar[j].jamMasuk, daftar[j + 1].jamMasuk) > 0) {
                tukar = 1;
            }
            if (tukar) {
                Tamu temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }
    simpanData();
    printf("Data diurutkan: yang masih di dalam dulu, lalu yang sudah keluar.\n");
    tampilkanTamu();
}

void cariTamu() {
if(jumlah == 0) {
    printf("Belum ada data tamu.\n");
    return;
}
char kunci[20];
bacaTeks("Nama yang dicari: ", kunci, sizeof(kunci));

int ketemu = 0;
    for(int i = 0; i < jumlah; i++) {
        if(strcmp(daftar[i].nama, kunci) == 0) {
            printf("%d. %s | Blok %s | Masuk %s | %s\n",
                i + 1, daftar[i].nama, daftar[i].blokTujuan, daftar[i].jamMasuk,
                daftar[i].status == 0 ? "Di dalam" : "Sudah keluar");
            ketemu = 1;
        }
    }
    if (ketemu == 0) printf("Data tidak ditemukan.\n");
}

void tampilkanRekap() {
    if(jumlah == 0) {
        printf("Belum ada data tamu.\n");
        return;
    }
    int diDalam = 0;
    int sudahKeluar = 0;

    for (int i = 0; i < jumlah; i++) {
        if(daftar[i].status == 0) {
            diDalam++;
        }else {
            sudahKeluar++;
        }
    }

    printf("\n=== REKAP TAMU ===\n");
    printf("Total tamu     : %d\n", jumlah);
    printf("Masih di dalam : %d\n", diDalam);
    printf("Sudah keluar   : %d\n", sudahKeluar);

    printf("\nTamu yang masih di dalam:\n");
    if(diDalam == 0) {
        printf("- Tidak ada.\n");
    }else {
        for (int i = 0; i < jumlah; i++) {
            if(daftar[i].status == 0) {
                printf("- %s | Blok %s | Masuk %s\n", daftar[i].nama, daftar[i].blokTujuan, daftar[i].jamMasuk);
            }
        }
    }
}

void hapusTamu() {
    if(jumlah == 0) {
        printf("Belum ada data tamu.\n");
        return;
    }
    tampilkanTamu();
    int nomor = bacaAngka("Nomor tamu yang dihapus: ");

    if(nomor < 1 || nomor > jumlah) {
        printf("Nomor tidak valid.\n");
        return;
    }
    char yakin[10];
    bacaTeks("Yakin hapus? (y/n): ", yakin, sizeof(yakin));
    if (yakin[0] != 'y' && yakin[0] != 'Y') {
        printf("Dibatalkan.\n");
        return;
    }
    for (int i = nomor -1; i < jumlah - 1; i++) {
        daftar[i] = daftar[i + 1];
    }
    jumlah--;
    simpanData();
    printf("Data tamu berhasil dihapus.\n");
}

int main () {
    muatData();
    if (jumlah == 0) {
        tambahTamu("Budi", "A12", "B 1234 CD", "2026-12-04 08:30:15");
        tambahTamu("Sari", "C03", "-", "2026-12-04 09:10:00");
        tambahTamu("Andi", "B07", "D 5678 EF", "2026-12-04 09:45:00");
        tambahTamu("Dewi", "A05", "-", "2026-12-04 10:20:30");
        tambahTamu("Rudi", "C11", "F 9012 GH", "2026-12-04 11:05:10");
    }

    int pilihan;
    char buf [10];

    do
    {
        printf ("\n1. Tampilkan Tamu\n2. Tambah Tamu\n3. Catat Jam Keluar\n4. Urutkan\n5. Cari Tamu\n6. Rekap\n7. Hapus Tamu\n0. Keluar\nPilih: ");
        if (fgets(buf, sizeof(buf),  stdin) == NULL) break;
        pilihan = -1;
        sscanf(buf, "%d", &pilihan);

        switch (pilihan){
            case 1: tampilkanTamu(); break;
            case 2: inputTamu(); break;
            case 3: catatKeluar(); break;
            case 4: urutkanTamu(); break;
            case 5: cariTamu(); break;
            case 6: tampilkanRekap(); break;
            case 7: hapusTamu(); break;
            case 0: printf("Selesai.\n"); break;
            default: printf("Pilihan tidak valid.\n");
        }
    } while (pilihan != 0);
    
    free(daftar);
    return 0;
}
