#ifndef LAB_MONITORING_HEADER_H
#define LAB_MONITORING_HEADER_H

#include "../alat/alat_listrik_header.h"

typedef struct {
    double total_energi;          /* Total konsumsi energi seluruh alat (kWh) */
    double total_kelebihan_arus;  /* Total kelebihan arus khusus status OVERLOAD (A) */
    int jml_normal;               /* Jumlah alat berstatus NORMAL */
    int jml_warning;              /* Jumlah alat berstatus WARNING */
    int jml_overload;             /* Jumlah alat berstatus OVERLOAD */
    int idx_energi_terbesar;      /* Indeks array alat dengan konsumsi energi terbesar (-1 jika kosong) */
} Rekapitulasi;

/* ===== INISIALISASI ===== */

/* I.S.  : rekap sembarang.
 * F.S.  : seluruh field rekap bernilai awal 0 (idx_energi_terbesar = -1).
 *
 * Parameter:
 * - rekap : (output) pointer ke struct Rekapitulasi yang akan diinisialisasi.
 */
void initRekapitulasi(Rekapitulasi *rekap);

/* ===== PENGELOLAAN ARRAY OF RECORD ===== */

/* I.S.  : daftar berisi *jumlah_data alat (*jumlah_data < max_kapasitas).
 * F.S.  : alat_baru ditambahkan di akhir array dan *jumlah_data bertambah 1.
 *
 * Parameter:
 * - daftar        : (input/output) array of AlatListrik tempat data disimpan.
 * - jumlah_data   : (input/output) pointer ke jumlah elemen valid saat ini di array daftar.
 * - max_kapasitas : (input) batas maksimum elemen yang boleh ditampung array (MAX_ALAT = 20).
 * - alat_baru     : (input) struct AlatListrik baru yang sudah lolos validasi dan komputasi.
 */
void tambahAlatKeDaftar(AlatListrik daftar[], int *jumlah_data, int max_kapasitas, AlatListrik alat_baru);

/* ===== KOMPUTASI REKAPITULASI ===== */

/* Menghitung total konsumsi energi (kWh) dari seluruh alat yang tercatat.
 *
 * Parameter:
 * - daftar      : (input) array berisi data peralatan listrik yang sudah tercatat.
 * - jumlah_data : (input) jumlah elemen valid di dalam array daftar (0..MAX_ALAT).
 *
 * Return:
 * - double : total akumulasi konsumsi energi dalam satuan kWh.
 */
double hitungTotalEnergi(const AlatListrik daftar[], int jumlah_data);

/* Menghitung total kelebihan arus (A) khusus untuk alat berstatus "OVERLOAD".
 *
 * Parameter:
 * - daftar      : (input) array berisi data peralatan listrik yang sudah tercatat.
 * - jumlah_data : (input) jumlah elemen valid di dalam array daftar (0..MAX_ALAT).
 *
 * Return:
 * - double : total akumulasi kelebihan arus dalam satuan Ampere (0.0 jika tidak ada OVERLOAD).
 */
double hitungTotalKelebihanArus(const AlatListrik daftar[], int jumlah_data);

/* I.S.  : jml_normal, jml_warning, jml_overload sembarang.
 * F.S.  : ketiga counter terisi jumlah alat sesuai masing-masing status.
 *
 * Parameter:
 * - daftar       : (input) array berisi data peralatan listrik yang sudah tercatat.
 * - jumlah_data  : (input) jumlah elemen valid di dalam array daftar.
 * - jml_normal   : (output) pointer ke counter jumlah alat berstatus "NORMAL".
 * - jml_warning  : (output) pointer ke counter jumlah alat berstatus "WARNING".
 * - jml_overload : (output) pointer ke counter jumlah alat berstatus "OVERLOAD".
 */
void hitungJumlahPerStatus(const AlatListrik daftar[], int jumlah_data,
                           int *jml_normal, int *jml_warning, int *jml_overload);

/* Mencari indeks array alat dengan konsumsi energi (kWh) terbesar.
 *
 * Parameter:
 * - daftar      : (input) array berisi data peralatan listrik yang sudah tercatat.
 * - jumlah_data : (input) jumlah elemen valid di dalam array daftar.
 *
 * Return:
 * - int : indeks elemen dengan energi terbesar, atau -1 jika jumlah_data <= 0.
 */
int cariIndeksEnergiTerbesar(const AlatListrik daftar[], int jumlah_data);

/* I.S.  : daftar berisi jumlah_data alat.
 * F.S.  : seluruh field struct rekap terbarui sesuai isi terbaru array daftar.
 *
 * Parameter:
 * - daftar      : (input) array berisi data peralatan listrik yang sudah tercatat.
 * - jumlah_data : (input) jumlah elemen valid di dalam array daftar.
 * - rekap       : (output) pointer ke struct Rekapitulasi yang akan diperbarui nilainya.
 */
void hitungRekapitulasi(const AlatListrik daftar[], int jumlah_data, Rekapitulasi *rekap);

/* ===== CETAK LAPORAN ===== */

/* I.S.  : daftar dan rekap sudah terisi.
 * F.S.  : menampilkan tabel seluruh data alat beserta ringkasan rekapitulasi ke layar.
 *
 * Parameter:
 * - daftar      : (input) array berisi data peralatan listrik yang akan ditampilkan.
 * - jumlah_data : (input) jumlah elemen valid di dalam array daftar.
 * - rekap       : (input) struct Rekapitulasi yang sudah dihitung (pass by value).
 */
void cetakLaporanMonitoring(const AlatListrik daftar[], int jumlah_data, Rekapitulasi rekap);

#endif
