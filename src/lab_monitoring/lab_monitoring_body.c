#include <stdio.h>
#include <string.h>
#include "lab_monitoring_header.h"

/* Fungsi bantu internal (private) untuk mengubah kode jenis ke teks */
static const char* getNamaJenis(int jenis) {
    switch (jenis) {
        case 1: return "DC";
        case 2: return "AC 1 Fasa";
        case 3: return "AC 3 Fasa";
        default: return "Tidak Valid";
    }
}

/* ===== INISIALISASI ===== */

void initRekapitulasi(Rekapitulasi *rekap) {
    rekap->total_energi = 0.0;
    rekap->total_kelebihan_arus = 0.0;
    rekap->jml_normal = 0;
    rekap->jml_warning = 0;
    rekap->jml_overload = 0;
    rekap->idx_energi_terbesar = -1;
}

/* ===== PENGELOLAAN ARRAY OF RECORD ===== */

void tambahAlatKeDaftar(AlatListrik daftar[], int *jumlah_data, int max_kapasitas, AlatListrik alat_baru) {
    if (*jumlah_data < max_kapasitas) {
        daftar[*jumlah_data] = alat_baru;
        (*jumlah_data)++;
    }
}

/* ===== KOMPUTASI REKAPITULASI ===== */

double hitungTotalEnergi(const AlatListrik daftar[], int jumlah_data) {
    double total = 0.0;
    int i;

    for (i = 0; i < jumlah_data; i++) {
        total += daftar[i].energi;
    }

    return total;
}

double hitungTotalKelebihanArus(const AlatListrik daftar[], int jumlah_data) {
    double total = 0.0;
    int i;

    for (i = 0; i < jumlah_data; i++) {
        if (strcmp(daftar[i].status, "OVERLOAD") == 0) {
            total += daftar[i].kelebihan_arus;
        }
    }

    return total;
}

void hitungJumlahPerStatus(const AlatListrik daftar[], int jumlah_data,
                           int *jml_normal, int *jml_warning, int *jml_overload) {
    int i;
    *jml_normal = 0;
    *jml_warning = 0;
    *jml_overload = 0;

    for (i = 0; i < jumlah_data; i++) {
        if (strcmp(daftar[i].status, "NORMAL") == 0) {
            (*jml_normal)++;
        } else if (strcmp(daftar[i].status, "WARNING") == 0) {
            (*jml_warning)++;
        } else if (strcmp(daftar[i].status, "OVERLOAD") == 0) {
            (*jml_overload)++;
        }
    }
}

int cariIndeksEnergiTerbesar(const AlatListrik daftar[], int jumlah_data) {
    int i, idx_max = 0;

    if (jumlah_data <= 0) {
        return -1;
    }

    for (i = 1; i < jumlah_data; i++) {
        if (daftar[i].energi > daftar[idx_max].energi) {
            idx_max = i;
        }
    }

    return idx_max;
}

void hitungRekapitulasi(const AlatListrik daftar[], int jumlah_data, Rekapitulasi *rekap) {
    rekap->total_energi = hitungTotalEnergi(daftar, jumlah_data);
    rekap->total_kelebihan_arus = hitungTotalKelebihanArus(daftar, jumlah_data);
    hitungJumlahPerStatus(daftar, jumlah_data,
                          &rekap->jml_normal, &rekap->jml_warning, &rekap->jml_overload);
    rekap->idx_energi_terbesar = cariIndeksEnergiTerbesar(daftar, jumlah_data);
}

/* ===== CETAK LAPORAN ===== */

void cetakLaporanMonitoring(const AlatListrik daftar[], int jumlah_data, Rekapitulasi rekap) {
    int i;

    printf("\nMONITORING BEBAN LISTRIK PERALATAN LABORATORIUM\n");

    if (jumlah_data <= 0) {
        printf("Belum ada data peralatan yang tercatat.\n\n");
        return;
    }

    printf("-------------------------------------------------------------------------------------------------\n");
    printf("%-6s %-26s %-11s %-13s %-16s %-13s %-10s\n",
           "Kode", "Nama Peralatan", "Jenis Alat", "Lama Operasi", "Arus Aktual (A)", "Energi (kWh)", "Status");
    printf("-------------------------------------------------------------------------------------------------\n");

    for (i = 0; i < jumlah_data; i++) {
        printf("%-6s %-26s %-11s %-13.0f %-16.2f %-13.2f %-10s\n",
               daftar[i].kode_alat,
               daftar[i].nama_alat,
               getNamaJenis(daftar[i].jenis),
               daftar[i].lama_operasi,
               daftar[i].arus_aktual,
               daftar[i].energi,
               daftar[i].status);
    }

    printf("-------------------------------------------------------------------------------------------------\n");
    printf("Total Konsumsi Energi : %.2f kWh\n", rekap.total_energi);
    printf("Total Kelebihan Arus  : %.2f A\n", rekap.total_kelebihan_arus);

    printf("\nJumlah Peralatan:\n");
    printf("NORMAL   : %d\n", rekap.jml_normal);
    printf("WARNING  : %d\n", rekap.jml_warning);
    printf("OVERLOAD : %d\n", rekap.jml_overload);

    if (rekap.idx_energi_terbesar >= 0 && rekap.idx_energi_terbesar < jumlah_data) {
        AlatListrik max_alat = daftar[rekap.idx_energi_terbesar];
        printf("\nKonsumsi Energi Terbesar:\n");
        printf("Kode alat    : %s\n", max_alat.kode_alat);
        printf("Nama alat    : %s\n", max_alat.nama_alat);
        printf("Lama Operasi : %.0f\n", max_alat.lama_operasi);
        printf("Energi       : %.2f kWh\n", max_alat.energi);
    }
    printf("\n");
}
