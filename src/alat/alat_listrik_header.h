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
 * F.S.  : kode terisi string unik otomatis berformat "A01", "A02", dst.
 *
 * Parameter:
 * - nomor_urut : (input) nomor urut alat sebagai dasar pembentukan kode.
 * - kode       : (output) string hasil kode alat berformat "A01", "A02", dst.
 */
void generateKodeAlat(int nomor_urut, char kode[]);

/* I.S.  : alat belum terisi data valid.
 * F.S.  : alat terisi data input yang sudah lolos validasi beserta
 *         hasil komputasi arus_aktual, energi, status, dan kelebihan_arus.
 *
 * Parameter:
 * - alat       : (output) pointer ke struct AlatListrik yang akan diisi data input.
 * - nomor_urut : (input) nomor urut alat sebagai dasar pembentukan kode alat.
 */
void inputDataAlat(AlatListrik *alat, int nomor_urut);

/* ===== VALIDATOR ===== */

/* Memeriksa apakah seluruh atribut input alat valid:
 * - kode_alat & nama_alat tidak kosong
 * - jenis bernilai 1, 2, atau 3
 * - tegangan, daya, faktor_daya, arus_maksimum, lama_operasi > 0
 *
 * Parameter:
 * - alat : (input) struct AlatListrik yang akan divalidasi.
 *
 * Return:
 * - boolean : true jika seluruh atribut input alat valid, false jika sebaliknya.
 */
boolean isValidAlat(AlatListrik alat);

/* ===== KOMPUTASI & EVALUASI ===== */

/* Menghitung arus aktual (Ampere) berdasarkan jenis beban:
 * 1 (DC): P / V | 2 (AC 1 Fasa): P / (V * PF) | 3 (AC 3 Fasa): P / (sqrt(3) * V * PF).
 *
 * Parameter:
 * - jenis    : (input) jenis beban listrik (1 = DC, 2 = AC 1 Fasa, 3 = AC 3 Fasa).
 * - daya     : (input) daya alat dalam satuan Watt (W).
 * - tegangan : (input) tegangan alat dalam satuan Volt (V).
 * - pf       : (input) faktor daya (Power Factor).
 *
 * Return:
 * - double : arus aktual dalam satuan Ampere (A).
 */
double hitungArusAktual(int jenis, double daya, double tegangan, double pf);

/* Menghitung konsumsi energi listrik dalam satuan kWh: (daya * lama_operasi) / 1000.0.
 *
 * Parameter:
 * - daya         : (input) daya alat dalam satuan Watt (W).
 * - lama_operasi : (input) lama operasi alat dalam satuan Jam.
 *
 * Return:
 * - double : konsumsi energi listrik dalam satuan kWh.
 */
double hitungEnergiKWh(double daya, double lama_operasi);

/* Menghitung persentase pembebanan: (arus_aktual / arus_maksimum) * 100.0.
 *
 * Parameter:
 * - arus_aktual   : (input) arus aktual alat dalam satuan Ampere (A).
 * - arus_maksimum : (input) arus maksimum alat dalam satuan Ampere (A).
 *
 * Return:
 * - double : persentase pembebanan dalam satuan persen (%).
 */
double hitungPersentaseBeban(double arus_aktual, double arus_maksimum);

/* I.S.  : persentase_beban sudah dihitung (>= 0).
 * F.S.  : status terisi "NORMAL" (<80%), "WARNING" (80%-100%), atau "OVERLOAD" (>100%).
 *
 * Parameter:
 * - persentase_beban : (input) persentase pembebanan alat dalam satuan persen (%).
 * - status           : (output) string status beban hasil evaluasi.
 */
void tentukanStatusBeban(double persentase_beban, char status[]);

/* Menghitung kelebihan arus (arus_aktual - arus_maksimum) jika status "OVERLOAD",
 * selain itu mengembalikan 0.0.
 *
 * Parameter:
 * - arus_aktual   : (input) arus aktual alat dalam satuan Ampere (A).
 * - arus_maksimum : (input) arus maksimum alat dalam satuan Ampere (A).
 * - status        : (input) status beban alat ("NORMAL", "WARNING", atau "OVERLOAD").
 *
 * Return:
 * - double : kelebihan arus dalam satuan Ampere (A), atau 0.0 jika tidak OVERLOAD.
 */
double hitungKelebihanArus(double arus_aktual, double arus_maksimum, const char status[]);

/* I.S.  : Data mentah alat (jenis, tegangan, daya, pf, arus_maksimum, lama_operasi) valid.
 * F.S.  : Field hasil komputasi (arus_aktual, energi, status, kelebihan_arus) terisi lengkap.
 *
 * Parameter:
 * - alat : (input/output) pointer ke struct AlatListrik yang akan dihitung nilai evaluasinya.
 */
void hitungEvaluasiAlat(AlatListrik *alat);

#endif
