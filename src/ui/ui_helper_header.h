#ifndef UI_HELPER_HEADER_H
#define UI_HELPER_HEADER_H

#include "../alat/boolean.h"

/* ===== TAMPILAN STATIS CLI ===== */

/* I.S.  : Layar siap mencetak header.
 * F.S.  : Menampilkan judul "SISTEM MONITORING BEBAN LISTRIK PERALATAN LABORATORIUM".
 */
void tampilkanHeaderAplikasi(void);

/* I.S.  : -
 * F.S.  : Menampilkan tabel referensi 3 jenis kelistrikan (DC, AC 1 Fasa, AC 3 Fasa).
 */
void tampilkanTabelJenisListrik(void);

/* I.S.  : -
 * F.S.  : Menampilkan daftar opsi menu utama (1. Input Data, 2. Cetak Data, 3. Keluar Program).
 */
void tampilkanMenuUtama(void);

/* I.S.  : pesan berisi teks pesan error yang akan ditampilkan.
 * F.S.  : Menampilkan pesan error validasi sesuai jenis teks yang diberikan.
 *
 * Parameter:
 * - pesan : (input) string teks pesan error validasi yang akan ditampilkan.
 */
void tampilkanPesanError(const char pesan[]);

/* ===== VALIDASI & PEMBACAAN KONTROL ===== */

/* Memeriksa apakah jumlah peralatan N berada pada rentang 1 <= n <= 20.
 *
 * Parameter:
 * - n : (input) jumlah peralatan yang akan divalidasi.
 *
 * Return:
 * - boolean : true jika 1 <= n <= 20, false jika sebaliknya.
 */
boolean isValidJumlahAlat(int n);

/* Memeriksa apakah pilihan menu bernilai 1, 2, atau 3.
 *
 * Parameter:
 * - pilihan : (input) nilai pilihan menu yang akan divalidasi.
 *
 * Return:
 * - boolean : true jika pilihan bernilai 1, 2, atau 3, false jika sebaliknya.
 */
boolean isValidMenu(int pilihan);

/* I.S.  : *n sembarang.
 * F.S.  : Membaca input jumlah peralatan N dari keyboard hingga valid (1 s.d. 20).
 *         Menampilkan pesan error wajib dari soal jika input tidak valid.
 *
 * Parameter:
 * - n : (output) pointer ke jumlah peralatan N hasil pembacaan input.
 */
void bacaJumlahAlat(int *n);

/* Meminta input opsi menu dari keyboard hingga bernilai 1, 2, atau 3,
 * lalu mengembalikan nilai pilihan yang valid.
 *
 * Return:
 * - int : nilai pilihan menu yang valid (1, 2, atau 3).
 */
int bacaPilihanMenu(void);

#endif
