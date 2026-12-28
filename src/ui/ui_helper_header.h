#ifndef UI_HELPER_HEADER_H
#define UI_HELPER_HEADER_H

#include "../alat/boolean.h"

/* ===== TAMPILAN STATIS CLI ===== */

/* I.S.  : Layar siap mencetak header.
 * F.S.  : Menampilkan judul "SISTEM MONITORING BEBAN LISTRIK PERALATAN LABORATORIUM". */
void tampilkanHeaderAplikasi(void);

/* I.S.  : -
 * F.S.  : Menampilkan tabel referensi 3 jenis kelistrikan (DC, AC 1 Fasa, AC 3 Fasa). */
void tampilkanTabelJenisListrik(void);

/* I.S.  : -
 * F.S.  : Menampilkan daftar opsi menu utama (1. Input Data, 2. Cetak Data, 3. Keluar Program). */
void tampilkanMenuUtama(void);

/* I.S.  : -
 * F.S.  : Menampilkan pesan error validasi sesuai jenis teks yang diberikan. */
void tampilkanPesanError(const char pesan[]);

/* ===== VALIDASI & PEMBACAAN KONTROL ===== */

/* Mengembalikan true jika N berada pada rentang 1 <= n <= 20. */
boolean isValidJumlahAlat(int n);

/* Mengembalikan true jika pilihan menu bernilai 1, 2, atau 3. */
boolean isValidMenu(int pilihan);

/* I.S.  : *n sembarang.
 * F.S.  : Membaca input jumlah peralatan N dari keyboard hingga valid (1 s.d. 20).
 *         Menampilkan pesan error wajib dari soal jika input tidak valid. */
void bacaJumlahAlat(int *n);

/* Meminta input opsi menu dari keyboard hingga bernilai 1, 2, atau 3,
 * lalu mengembalikan nilai pilihan yang valid. */
int bacaPilihanMenu(void);

#endif
