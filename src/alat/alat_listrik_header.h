#ifndef ALAT_LISTRIK_HEADER_H
#define ALAT_LISTRIK_HEADER_H

#include "boolean.h"

#define MAX_ALAT 20

typedef struct {
    char kode_alat[10];      /* Contoh: "A01", "A02", ... */
    char nama_alat[50];      /* Contoh: "Motor DC Conveyor" */
    int jenis;               /* 1 = DC, 2 = AC 1 Fasa, 3 = AC 3 Fasa */
    double tegangan;         /* Volt (V) */
    double daya;             /* Watt (W) */
    double faktor_daya;      /* PF (Power Factor) */
    double arus_maksimum;    /* Ampere (A) */
    double lama_operasi;     /* Jam */
    double arus_aktual;      /* Ampere (A) - hasil komputasi */
    double energi;           /* kWh - hasil komputasi */
    double kelebihan_arus;   /* Ampere (A) - > 0 hanya jika OVERLOAD */
    char status[15];         /* "NORMAL", "WARNING", "OVERLOAD" */
} AlatListrik;

/* ===== KONSTRUKTOR & INPUT ===== */

/* I.S.  : nomor_urut >= 1.
 * F.S.  : kode terisi string unik otomatis berformat "A01", "A02", dst. */
void generateKodeAlat(int nomor_urut, char kode[]);

/* I.S.  : alat belum terisi data valid.
 * F.S.  : alat terisi data input yang sudah lolos validasi beserta
 *         hasil komputasi arus_aktual, energi, status, dan kelebihan_arus. */
void inputDataAlat(AlatListrik *alat, int nomor_urut);

/* ===== VALIDATOR ===== */

/* Mengembalikan true jika seluruh atribut input alat valid:
 * - kode_alat & nama_alat tidak kosong
 * - jenis bernilai 1, 2, atau 3
 * - tegangan, daya, faktor_daya, arus_maksimum, lama_operasi > 0 */
boolean isValidAlat(AlatListrik alat);

/* ===== KOMPUTASI & EVALUASI ===== */

/* Menghitung arus aktual (Ampere) berdasarkan jenis beban:
 * 1 (DC): P / V | 2 (AC 1 Fasa): P / (V * PF) | 3 (AC 3 Fasa): P / (sqrt(3) * V * PF) */
double hitungArusAktual(int jenis, double daya, double tegangan, double pf);

/* Menghitung konsumsi energi listrik dalam satuan kWh: (daya * lama_operasi) / 1000.0 */
double hitungEnergiKWh(double daya, double lama_operasi);

/* Menghitung persentase pembebanan: (arus_aktual / arus_maksimum) * 100.0 */
double hitungPersentaseBeban(double arus_aktual, double arus_maksimum);

/* I.S.  : persentase_beban sudah dihitung (>= 0).
 * F.S.  : status terisi "NORMAL" (<80%), "WARNING" (80%-100%), atau "OVERLOAD" (>100%). */
void tentukanStatusBeban(double persentase_beban, char status[]);

/* Menghitung kelebihan arus (arus_aktual - arus_maksimum) jika status "OVERLOAD",
 * selain itu mengembalikan 0.0. */
double hitungKelebihanArus(double arus_aktual, double arus_maksimum, const char status[]);

/* I.S.  : Data mentah alat (jenis, tegangan, daya, pf, arus_maksimum, lama_operasi) valid.
 * F.S.  : Field hasil komputasi (arus_aktual, energi, status, kelebihan_arus) terisi lengkap. */
void hitungEvaluasiAlat(AlatListrik *alat);

#endif
