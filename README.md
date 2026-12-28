# Sistem Monitoring dan Evaluasi Beban Listrik Laboratorium

**Aplikasi CLI berbasis bahasa C dengan pendekatan modular dan struktur data Array of Record**

Proyek Tugas Besar mata kuliah Pemrograman Dasar — mencatat, menghitung, mengevaluasi, dan merekapitulasi penggunaan peralatan listrik di laboratorium (maksimal **20 alat**).

Spesifikasi lengkap proyek mengacu pada [`SPEC.md`](./SPEC.md).

---

## Daftar Isi

1. [Deskripsi Proyek](#deskripsi-proyek)
2. [Fitur Utama](#fitur-utama)
3. [Struktur Data](#struktur-data)
4. [Rumus Komputasi](#rumus-komputasi)
5. [Aturan Validasi dan Pesan Error](#aturan-validasi-dan-pesan-error)
6. [Arsitektur Program](#arsitektur-program)
7. [Alur Program Utama](#alur-program-utama)
8. [Struktur Direktori](#struktur-direktori)
9. [Dokumentasi Modul dan Fungsi](#dokumentasi-modul-dan-fungsi)
   - [Modul `alat` — `alat_listrik_header.h`](#modul-alat--alat_listrik_headerh)
   - [Modul `lab_monitoring` — `lab_monitoring_header.h`](#modul-lab_monitoring--lab_monitoring_headerh)
   - [Modul `ui` — `ui_helper_header.h`](#modul-ui--ui_helper_headerh)
   - [Program Utama — `main.c`](#program-utama--mainc)
10. [Data Uji dan Contoh Keluaran](#data-uji-dan-contoh-keluaran)
11. [Catatan Implementasi](#catatan-implementasi)
12. [Status Implementasi Repositori](#status-implementasi-repositori)

---

## Deskripsi Proyek

Laboran membutuhkan aplikasi untuk mencatat peralatan listrik yang digunakan di laboratorium, menghitung arus listrik aktual sesuai jenis beban (DC, AC 1 Fasa, AC 3 Fasa), menghitung konsumsi energi, mengevaluasi kondisi pembebanan (`NORMAL`, `WARNING`, `OVERLOAD`), serta menghasilkan rekapitulasi penggunaan.

Aplikasi berjalan sepenuhnya di **Command Line Interface (CLI)** dan menggunakan pendekatan **modular** dengan pemisahan tanggung jawab antar modul:

- input dan validasi data,
- komputasi kelistrikan,
- rekapitulasi dan pengelolaan array of record,
- tampilan laporan,
- orkestrasi program utama.

## Fitur Utama

1. Mencatat data peralatan listrik dengan kapasitas maksimal $N \in [1, 20]$.
2. Memvalidasi seluruh input dari pengguna.
3. Menghitung arus listrik aktual berdasarkan jenis beban (DC, AC 1 Fasa, AC 3 Fasa).
4. Menghitung konsumsi energi (kWh) setiap peralatan.
5. Menentukan status pembebanan peralatan (`NORMAL`, `WARNING`, `OVERLOAD`).
6. Menghitung kelebihan arus khusus peralatan berstatus `OVERLOAD`.
7. Melakukan rekapitulasi data:
   - total konsumsi energi,
   - total kelebihan arus,
   - jumlah peralatan per status,
   - peralatan dengan konsumsi energi terbesar.
8. Menampilkan hasil perhitungan dan rekapitulasi melalui modul tampilan terpisah.

---

## Struktur Data

Seluruh data kelistrikan disimpan dalam struktur data **Array of Record** dengan maksimal elemen `MAX_ALAT = 20`.

### Record `AlatListrik`

Didefinisikan pada `src/alat/alat_listrik_header.h`.

| Field | Tipe Data | Keterangan |
| :--- | :--- | :--- |
| `kode_alat` | `char[10]` | Kode unik alat (contoh: `A01`, `A02`) |
| `nama_alat` | `char[50]` | Nama peralatan listrik |
| `jenis` | `int` | Kode jenis kelistrikan: `1` DC, `2` AC 1 Fasa, `3` AC 3 Fasa |
| `tegangan` | `double` | Tegangan kerja $V$ dalam Volt (V) |
| `daya` | `double` | Daya aktif masukan $P$ dalam Watt (W) |
| `faktor_daya` | `double` | Faktor daya ($PF$) |
| `arus_maksimum` | `double` | Arus maksimum yang diizinkan dalam Ampere (A) |
| `lama_operasi` | `double` | Durasi penggunaan alat dalam Jam |
| `arus_aktual` | `double` | *(Hasil Komputasi)* Arus listrik aktual dalam Ampere (A) |
| `energi` | `double` | *(Hasil Komputasi)* Konsumsi energi dalam kWh |
| `kelebihan_arus` | `double` | *(Hasil Komputasi)* Selisih arus jika `OVERLOAD`, jika tidak `0` |
| `status` | `char[15]` | *(Hasil Komputasi)* `"NORMAL"`, `"WARNING"`, atau `"OVERLOAD"` |

### Record `Rekapitulasi`

Didefinisikan pada `src/lab_monitoring/lab_monitoring_header.h`.

| Field | Tipe Data | Keterangan |
| :--- | :--- | :--- |
| `total_energi` | `double` | Total konsumsi energi seluruh alat (kWh) |
| `total_kelebihan_arus` | `double` | Total kelebihan arus khusus status `OVERLOAD` (A) |
| `jml_normal` | `int` | Jumlah alat berstatus `NORMAL` |
| `jml_warning` | `int` | Jumlah alat berstatus `WARNING` |
| `jml_overload` | `int` | Jumlah alat berstatus `OVERLOAD` |
| `idx_energi_terbesar` | `int` | Indeks array alat dengan energi terbesar (`-1` jika kosong) |

---

## Rumus Komputasi

### Jenis Kelistrikan

| Kode | Jenis Peralatan | Karakteristik |
| :--: | :--- | :--- |
| `1` | Beban DC | Menggunakan tegangan dan arus DC |
| `2` | Beban AC 1 Fasa | Menggunakan tegangan AC dan faktor daya |
| `3` | Beban AC 3 Fasa | Menggunakan tegangan antar-fasa (diasumsikan seimbang) dan faktor daya |

### Arus Aktual

- **Beban DC (`jenis == 1`)**

  $$I = \frac{P}{V}$$

- **Beban AC 1 Fasa (`jenis == 2`)**

  $$I = \frac{P}{V \times PF}$$

- **Beban AC 3 Fasa (`jenis == 3`)**

  $$I = \frac{P}{\sqrt{3} \times V \times PF}$$

### Konsumsi Energi

Dinyatakan dalam satuan **kWh**:

$$\text{Energi} = \frac{\text{Daya} \times \text{LamaOperasi}}{1000}$$

### Evaluasi Pembebanan dan Status

1. **Persentase Beban**

   $$\text{PersentaseBeban} = \frac{\text{ArusAktual}}{\text{ArusMaksimum}} \times 100\%$$

2. **Penentuan Status**
   - `NORMAL`: jika $\text{PersentaseBeban} < 80\%$
   - `WARNING`: jika $80\% \le \text{PersentaseBeban} \le 100\%$
   - `OVERLOAD`: jika $\text{PersentaseBeban} > 100\%$

3. **Kelebihan Arus**
   - Jika status `OVERLOAD`: $\text{KelebihanArus} = \text{ArusAktual} - \text{ArusMaksimum}$
   - Jika status `NORMAL` atau `WARNING`: $\text{KelebihanArus} = 0$

### Rekapitulasi

- $\text{TotalEnergi} = \sum_{i=1}^{N} \text{Energi}_i$
- $\text{TotalKelebihanArus} = \sum_{i=1}^{N} \text{KelebihanArus}_i$ (hanya alat berstatus `OVERLOAD`)
- **Jumlah Peralatan per Status**: frekuensi kemunculan `"NORMAL"`, `"WARNING"`, dan `"OVERLOAD"`
- **Konsumsi Energi Terbesar**: elemen dengan nilai `energi` maksimum; informasinya meliputi `kode`, `nama`, `lama_operasi`, dan `energi`

---

## Aturan Validasi dan Pesan Error

| Tahapan | Aturan Validasi | Pesan Error (Exact Match) | Aksi Jika Gagal |
| :--- | :--- | :--- | :--- |
| **Input Jumlah Alat ($N$)** | $1 \le N \le 20$ | `"Jumlah peralatan tidak valid! Masukkan jumlah peralatan antara 1 sampai 20"` | Minta input ulang $N$ sampai valid |
| **Input Pilihan Menu** | Hanya `1`, `2`, atau `3` | `"nilai opsi menu tidak valid, masukan nilai 1, 2 atau 3."` | Minta input ulang opsi menu sampai valid |
| **Input Data Alat** | `kode` dan `nama` tidak boleh kosong; `jenis` hanya `1`, `2`, atau `3`; `tegangan`, `daya`, `faktor_daya`, `arus_maks`, dan `lama_operasi` harus $> 0$ | `"Data penggunaan alat kelistrikan tidak valid!\nUlangi pengisian data."` | Minta pengguna mengisi ulang data alat tersebut |

> **Catatan `kode` alat:** Spesifikasi menyebut kode dapat dibuat unik secara otomatis (mis. `A01`, `A02`), namun contoh I/O memperlihatkan pengguna mengetikkan `Kode Alat: A04` secara manual. Karena itu implementasi perlu mendukung input manual sesuai contoh I/O (dengan syarat tidak kosong) sekaligus menyediakan fungsi `generateKodeAlat` untuk pembuatan kode otomatis.

---

## Arsitektur Program

Aplikasi menggunakan arsitektur **berlapis (layered) modular** dengan pemisahan header (antarmuka/kontrak) dan body (implementasi):

```text
┌─────────────────────────────────────────────────────────────┐
│                      Program Utama (main.c)                 │
│      Inisialisasi N, loop menu, orkestrasi alur program     │
└───────────────┬──────────────────────┬──────────────────────┘
                │                      │
        ┌───────▼────────┐     ┌───────▼──────────────┐
        │  Modul ui      │     │  Modul alat          │
        │ ui_helper      │     │  alat_listrik        │
        │ (tampilan,     │     │  (record AlatListrik,│
        │  validasi &    │     │  validasi data,      │
        │  input kontrol)│     │  komputasi listrik)  │
        └────────────────┘     └───────┬──────────────┘
                                       │ include header
                               ┌───────▼──────────────┐
                               │ Modul lab_monitoring │
                               │ (array of record,    │
                               │  rekapitulasi,       │
                               │  cetak laporan)      │
                               └──────────────────────┘
```

### Prinsip Pemisahan Tanggung Jawab

| Lapisan / Modul | Tanggung Jawab | Tidak Bertanggung Jawab atas |
| :--- | :--- | :--- |
| `ui` (`ui_helper_header.h`) | Menampilkan header, tabel referensi jenis kelistrikan, menu utama, pesan error; memvalidasi dan membaca input kontrol ($N$ dan pilihan menu) | Data peralatan, komputasi kelistrikan, rekapitulasi |
| `alat` (`alat_listrik_header.h`) | Mendefinisikan record `AlatListrik`; generate kode alat; input & validasi data alat; komputasi arus, energi, persentase beban, status, kelebihan arus | Pengelolaan array, rekap total, tampilan laporan |
| `lab_monitoring` (`lab_monitoring_header.h`) | Mendefinisikan record `Rekapitulasi`; inisialisasi rekap; pengelolaan array of record; perhitungan rekap; pencetakan laporan | Pembacaan input dari keyboard, validasi input |
| `main` (`main.c`) | Mengatur inisialisasi $N$, perulangan menu utama, dan memanggil modul-modul sesuai alur | Detail implementasi komputasi/tampilan per modul |

### Ketergantungan Antar Modul

```text
ui_helper_header.h        → boolean.h
alat_listrik_header.h     → boolean.h
lab_monitoring_header.h   → alat_listrik_header.h
lab_monitoring_body.c     → lab_monitoring_header.h, <stdio.h>, <string.h>
main.c                    → seluruh header modul (ui, alat, lab_monitoring)
```

- `boolean.h` menyediakan tipe `boolean` beserta nilai `true`/`false`.
- `lab_monitoring` bergantung pada `alat` karena bekerja dengan array `AlatListrik`.
- `ui` dan `alat` tidak saling bergantung langsung sehingga dapat diuji secara terpisah.
- `lab_monitoring_body.c` memakai fungsi bantu internal `static const char* getNamaJenis(int jenis)` untuk mengonversi kode jenis menjadi teks (`DC`, `AC 1 Fasa`, `AC 3 Fasa`); fungsi ini bersifat *private* bagi modul tersebut.

### Alasan Desain

1. **Modularitas**: setiap modul memiliki satu tanggung jawab utama sehingga mudah dipahami, diuji, dan dipelihara.
2. **Struktur data terpusat**: `AlatListrik` menjadi satu-satunya sumber kebenaran bentuk data peralatan.
3. **Kontrak jelas**: header mendokumentasikan I.S. (Initial State) dan F.S. (Final State) setiap fungsi.
4. **Pemisahan I/O dan logika**: perhitungan murni dipisahkan dari pembacaan input dan pencetakan sehingga komputasi dapat diverifikasi secara independen.

---

## Alur Program Utama

```text
Mulai
  │
  ├─► Tampilkan header aplikasi
  ├─► Tampilkan tabel referensi Jenis Kelistrikan
  ├─► Baca jumlah peralatan N (1 ≤ N ≤ 20, ulangi hingga valid)
  │
  └─► Loop menu utama:
        │
        ├─► Tampilkan menu utama dan baca pilihan menu (1/2/3, ulangi hingga valid)
        │
        ├── pilihan 1: Input Data
        │     ├─► Input & validasi data alat (ulangi hingga valid)
        │     ├─► Tambahkan alat ke array of record
        │     ├─► Hitung evaluasi alat (arus aktual, energi, status, kelebihan arus)
        │     └─► Perbarui rekapitulasi
        │
        ├── pilihan 2: Cetak Data
        │     └─► Tampilkan tabel seluruh alat + ringkasan rekapitulasi
        │
        └── pilihan 3: Keluar Program
              ├─► Tampilkan "Program selesai."
              └─► Selesai
```

---

## Struktur Direktori

```text
tubes/
├── SPEC.md                              # Spesifikasi teknis proyek
├── README.md                            # Dokumentasi proyek (file ini)
└── src/
    ├── main.c                           # Program utama (orkestrator)
    ├── alat/
    │   └── alat_listrik_header.h        # Header: record AlatListrik, input, validasi, komputasi
    ├── lab_monitoring/
    │   ├── lab_monitoring_header.h      # Header: record Rekapitulasi, array of record, rekap, laporan
    │   └── lab_monitoring_body.c        # Implementasi modul lab_monitoring
    └── ui/
        └── ui_helper_header.h           # Header: tampilan CLI, validasi & input kontrol
```

> **Catatan:** `boolean.h`, implementasi `alat` dan `ui`, serta isi `main.c` belum tersedia pada repositori saat ini (lihat [Status Implementasi Repositori](#status-implementasi-repositori)).

---

## Dokumentasi Modul dan Fungsi

### Modul `alat` — `alat_listrik_header.h`

**Lokasi:** `src/alat/alat_listrik_header.h`
**Ketergantungan:** `boolean.h`

Modul ini mendefinisikan record `AlatListrik`, konstanta kapasitas `MAX_ALAT` bernilai `20`, serta fungsi input, validasi, dan komputasi kelistrikan untuk satu alat.

#### `generateKodeAlat`

```c
void generateKodeAlat(int nomor_urut, char kode[]);
```

Membuat kode alat unik secara otomatis berdasarkan nomor urut.

- **I.S.** : `nomor_urut >= 1`.
- **F.S.** : `kode` terisi string unik berformat `"A01"`, `"A02"`, dst.
- **Parameter:** `nomor_urut` — nomor urut alat; `kode` — buffer output string kode.

#### `inputDataAlat`

```c
void inputDataAlat(AlatListrik *alat, int nomor_urut);
```

Meminta pengguna mengisi data peralatan baru, memvalidasi input dengan `isValidAlat`, dan mengulang pengisian hingga data valid. Setelah valid, hasil komputasi (`arus_aktual`, `energi`, `status`, `kelebihan_arus`) diisi dengan memanggil `hitungEvaluasiAlat`.

- **I.S.** : `alat` belum terisi data valid.
- **F.S.** : `alat` terisi data input yang sudah lolos validasi beserta hasil komputasi.
- **Parameter:** `alat` — pointer record tujuan; `nomor_urut` — nomor urut alat (untuk pembuatan kode otomatis).

#### `isValidAlat`

```c
boolean isValidAlat(AlatListrik alat);
```

Memvalidasi seluruh atribut input alat dan mengembalikan `true` jika semuanya valid.

- **Kriteria valid:**
  - `kode_alat` dan `nama_alat` tidak kosong,
  - `jenis` bernilai `1`, `2`, atau `3`,
  - `tegangan`, `daya`, `faktor_daya`, `arus_maksimum`, dan `lama_operasi` semuanya $> 0$.
- **Return:** `true` jika valid, `false` jika tidak.
- Jika gagal, pesan error yang ditampilkan adalah:
  `"Data penggunaan alat kelistrikan tidak valid!\nUlangi pengisian data."`

#### `hitungArusAktual`

```c
double hitungArusAktual(int jenis, double daya, double tegangan, double pf);
```

Menghitung arus aktual dalam Ampere berdasarkan jenis beban:

| `jenis` | Rumus |
| :--: | :--- |
| `1` (DC) | $P / V$ |
| `2` (AC 1 Fasa) | $P / (V \times PF)$ |
| `3` (AC 3 Fasa) | $P / (\sqrt{3} \times V \times PF)$ |

- **Return:** arus aktual dalam satuan Ampere (A).

#### `hitungEnergiKWh`

```c
double hitungEnergiKWh(double daya, double lama_operasi);
```

Menghitung konsumsi energi listrik dalam satuan kWh dengan rumus $(daya \times lama\_operasi) / 1000$.

- **Return:** konsumsi energi dalam kWh.

#### `hitungPersentaseBeban`

```c
double hitungPersentaseBeban(double arus_aktual, double arus_maksimum);
```

Menghitung persentase pembebanan dengan rumus $(arus\_aktual / arus\_maksimum) \times 100$.

- **Return:** persentase beban.

#### `tentukanStatusBeban`

```c
void tentukanStatusBeban(double persentase_beban, char status[]);
```

Menentukan status pembebanan berdasarkan persentase beban dan menuliskannya ke buffer `status`.

- **I.S.** : `persentase_beban` sudah dihitung ($\ge 0$).
- **F.S.** : `status` terisi:
  - `"NORMAL"` jika persentase $< 80\%$,
  - `"WARNING"` jika $80\% \le$ persentase $\le 100\%$,
  - `"OVERLOAD"` jika persentase $> 100\%$.

#### `hitungKelebihanArus`

```c
double hitungKelebihanArus(double arus_aktual, double arus_maksimum, const char status[]);
```

Menghitung kelebihan arus hanya jika `status` berisi `"OVERLOAD"`, yaitu `arus_aktual - arus_maksimum`. Untuk status `NORMAL` atau `WARNING`, mengembalikan `0.0`.

- **Return:** kelebihan arus dalam Ampere.

#### `hitungEvaluasiAlat`

```c
void hitungEvaluasiAlat(AlatListrik *alat);
```

Mengorkestrasi seluruh komputasi evaluasi untuk satu alat: menghitung arus aktual, energi, persentase beban, status, dan kelebihan arus, lalu menyimpan hasilnya ke field-field komputasi pada `*alat`.

- **I.S.** : data mentah alat (`jenis`, `tegangan`, `daya`, `faktor_daya`, `arus_maksimum`, `lama_operasi`) valid.
- **F.S.** : field `arus_aktual`, `energi`, `status`, dan `kelebihan_arus` terisi lengkap.

---

### Modul `lab_monitoring` — `lab_monitoring_header.h`

**Lokasi:** `src/lab_monitoring/lab_monitoring_header.h`
**Implementasi:** `src/lab_monitoring/lab_monitoring_body.c`
**Ketergantungan:** `alat_listrik_header.h`

Modul ini mendefinisikan record `Rekapitulasi`, pengelolaan array of record `AlatListrik`, perhitungan rekapitulasi agregat, dan pencetakan laporan monitoring.

#### `initRekapitulasi`

```c
void initRekapitulasi(Rekapitulasi *rekap);
```

Menginisialisasi seluruh field `Rekapitulasi` ke nilai awal nol, dengan `idx_energi_terbesar = -1`.

- **I.S.** : `rekap` sembarang.
- **F.S.** : `total_energi = 0`, `total_kelebihan_arus = 0`, `jml_normal = 0`, `jml_warning = 0`, `jml_overload = 0`, `idx_energi_terbesar = -1`.

#### `tambahAlatKeDaftar`

```c
void tambahAlatKeDaftar(AlatListrik daftar[], int *jumlah_data, int max_kapasitas, AlatListrik alat_baru);
```

Menambahkan `alat_baru` ke akhir array `daftar` selama `*jumlah_data < max_kapasitas`, lalu menaikkan `*jumlah_data` sebesar 1.

- **I.S.** : `daftar` berisi `*jumlah_data` alat dengan `*jumlah_data < max_kapasitas`.
- **F.S.** : `alat_baru` ditambahkan di akhir array dan `*jumlah_data` bertambah 1 (tidak terjadi apa-apa bila kapasitas penuh).
- **Parameter:**
  - `daftar` — array of `AlatListrik` (input/output),
  - `jumlah_data` — pointer jumlah elemen valid saat ini (input/output),
  - `max_kapasitas` — batas maksimum elemen (`MAX_ALAT = 20`),
  - `alat_baru` — record alat valid yang sudah dikomputasi.

#### `hitungTotalEnergi`

```c
double hitungTotalEnergi(const AlatListrik daftar[], int jumlah_data);
```

Menjumlahkan field `energi` dari seluruh `jumlah_data` elemen pada `daftar`.

- **Return:** total konsumsi energi dalam kWh.

#### `hitungTotalKelebihanArus`

```c
double hitungTotalKelebihanArus(const AlatListrik daftar[], int jumlah_data);
```

Menjumlahkan field `kelebihan_arus` hanya untuk elemen yang berstatus `"OVERLOAD"`.

- **Return:** total kelebihan arus dalam Ampere (`0.0` jika tidak ada alat `OVERLOAD`).

#### `hitungJumlahPerStatus`

```c
void hitungJumlahPerStatus(const AlatListrik daftar[], int jumlah_data,
                           int *jml_normal, int *jml_warning, int *jml_overload);
```

Menghitung banyaknya alat untuk masing-masing status (`"NORMAL"`, `"WARNING"`, `"OVERLOAD"`) dan menuliskan hasilnya melalui parameter output.

- **I.S.** : `jml_normal`, `jml_warning`, `jml_overload` sembarang.
- **F.S.** : ketiga counter terisi jumlah alat sesuai statusnya (counter di-reset ke 0 terlebih dahulu pada awal fungsi).

#### `cariIndeksEnergiTerbesar`

```c
int cariIndeksEnergiTerbesar(const AlatListrik daftar[], int jumlah_data);
```

Mencari indeks elemen dengan nilai `energi` terbesar dalam array. Bila terdapat nilai energi yang sama, elemen pertama yang ditemukan dipertahankan sebagai indeks maksimum.

- **Return:** indeks elemen dengan energi terbesar, atau `-1` jika `jumlah_data <= 0`.

#### `hitungRekapitulasi`

```c
void hitungRekapitulasi(const AlatListrik daftar[], int jumlah_data, Rekapitulasi *rekap);
```

Memperbarui seluruh field `*rekap` berdasarkan isi terbaru array `daftar` dengan memanggil:

1. `hitungTotalEnergi`,
2. `hitungTotalKelebihanArus`,
3. `hitungJumlahPerStatus`,
4. `cariIndeksEnergiTerbesar`.

- **I.S.** : `daftar` berisi `jumlah_data` alat.
- **F.S.** : seluruh field `rekap` terbarui sesuai isi array.

#### `cetakLaporanMonitoring`

```c
void cetakLaporanMonitoring(const AlatListrik daftar[], int jumlah_data, Rekapitulasi rekap);
```

Menampilkan laporan monitoring ke layar, meliputi:

1. Judul `MONITORING BEBAN LISTRIK PERALATAN LABORATORIUM`.
2. Pesan `Belum ada data peralatan yang tercatat.` bila `jumlah_data <= 0`.
3. Tabel seluruh alat dengan kolom: `Kode`, `Nama Peralatan`, `Jenis Alat`, `Lama Operasi`, `Arus Aktual (A)`, `Energi (kWh)`, `Status`.
4. Ringkasan rekapitulasi:
   - Total Konsumsi Energi (kWh),
   - Total Kelebihan Arus (A),
   - Jumlah Peralatan per status (`NORMAL`, `WARNING`, `OVERLOAD`),
   - Konsumsi Energi Terbesar (kode alat, nama alat, lama operasi, energi) bila indeks energi terbesar valid.

- **Parameter:** `daftar` (input), `jumlah_data` (input), `rekap` (pass by value).
- **Fungsi bantu internal:** `getNamaJenis(int jenis)` (bersifat `static` di `lab_monitoring_body.c`) mengubah kode jenis `1`/`2`/`3` menjadi teks `"DC"`/`"AC 1 Fasa"`/`"AC 3 Fasa"`, atau `"Tidak Valid"` untuk kode lain.

---

### Modul `ui` — `ui_helper_header.h`

**Lokasi:** `src/ui/ui_helper_header.h`
**Ketergantungan:** `../alat/boolean.h`

Modul ini menangani seluruh tampilan statis CLI, pesan error, validasi input kontrol, dan pembacaan input kontrol ($N$ serta pilihan menu).

#### `tampilkanHeaderAplikasi`

```c
void tampilkanHeaderAplikasi(void);
```

Menampilkan judul aplikasi: `"SISTEM MONITORING BEBAN LISTRIK PERALATAN LABORATORIUM"`.

- **I.S.** : layar siap mencetak header.
- **F.S.** : judul aplikasi tampil di layar.

#### `tampilkanTabelJenisListrik`

```c
void tampilkanTabelJenisListrik(void);
```

Menampilkan tabel referensi tiga jenis kelistrikan (DC, AC 1 Fasa, AC 3 Fasa).

- **F.S.** : tabel referensi jenis kelistrikan tampil di layar.

#### `tampilkanMenuUtama`

```c
void tampilkanMenuUtama(void);
```

Menampilkan daftar opsi menu utama:

1. Input Data
2. Cetak Data
3. Keluar Program

- **F.S.** : daftar menu utama tampil di layar.

#### `tampilkanPesanError`

```c
void tampilkanPesanError(const char pesan[]);
```

Menampilkan pesan error validasi sesuai teks yang diberikan.

- **Parameter:** `pesan` — string pesan error yang akan ditampilkan (misalnya pesan error wajib dari spesifikasi).

#### `isValidJumlahAlat`

```c
boolean isValidJumlahAlat(int n);
```

Memeriksa apakah jumlah peralatan `n` berada pada rentang $1 \le n \le 20$.

- **Return:** `true` jika valid, `false` jika tidak.

#### `isValidMenu`

```c
boolean isValidMenu(int pilihan);
```

Memeriksa apakah pilihan menu bernilai `1`, `2`, atau `3`.

- **Return:** `true` jika valid, `false` jika tidak.

#### `bacaJumlahAlat`

```c
void bacaJumlahAlat(int *n);
```

Membaca input jumlah peralatan $N$ dari keyboard hingga valid ($1 \le N \le 20$). Jika input tidak valid, menampilkan pesan error wajib:

`"Jumlah peralatan tidak valid! Masukkan jumlah peralatan antara 1 sampai 20"`

lalu meminta input ulang.

- **I.S.** : `*n` sembarang.
- **F.S.** : `*n` berisi nilai valid dalam rentang 1 sampai 20.

#### `bacaPilihanMenu`

```c
int bacaPilihanMenu(void);
```

Meminta input opsi menu dari keyboard hingga bernilai `1`, `2`, atau `3`. Jika tidak valid, menampilkan pesan error wajib:

`"nilai opsi menu tidak valid, masukan nilai 1, 2 atau 3."`

lalu meminta input ulang.

- **Return:** nilai pilihan menu yang valid (`1`, `2`, atau `3`).

---

### Program Utama — `main.c`

**Lokasi:** `src/main.c`

`main.c` berperan sebagai orkestrator yang menghubungkan seluruh modul tanpa menduplikasi logika di dalamnya. Tanggung jawab yang diharapkan:

1. Mendeklarasikan array of record `AlatListrik daftar[MAX_ALAT]`, variabel `jumlah_data = 0`, dan struct `Rekapitulasi rekap`.
2. Memanggil `initRekapitulasi(&rekap)`.
3. Memanggil `tampilkanHeaderAplikasi()` dan `tampilkanTabelJenisListrik()`.
4. Memanggil `bacaJumlahAlat(&n)` untuk memperoleh $N$ yang valid.
5. Menjalankan loop menu utama:
   - menampilkan menu dengan `tampilkanMenuUtama()` dan membaca pilihan dengan `bacaPilihanMenu()`;
   - **Pilihan 1 (Input Data):** memanggil `inputDataAlat` untuk alat baru, menambahkan ke array dengan `tambahAlatKeDaftar`, lalu memperbarui rekap dengan `hitungRekapitulasi` (komputasi alat dijalankan di dalam alur input/evaluasi);
   - **Pilihan 2 (Cetak Data):** memanggil `cetakLaporanMonitoring(daftar, jumlah_data, rekap)`;
   - **Pilihan 3 (Keluar Program):** menampilkan `"Program selesai."` dan menghentikan program.

> **Catatan:** `src/main.c` pada repositori saat ini masih kosong sehingga fungsi orkestrasi di atas belum terimplementasi.

---

## Data Uji dan Contoh Keluaran

### Tabel Data Simulasi

| Kode | Nama Alat | Jenis | Tegangan (V) | Daya (W) | PF | Arus Maks (A) | Lama (Jam) | Arus Aktual (A) | Energi (kWh) | Status | Kelebihan Arus |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- | :---: |
| A01 | Motor DC Conveyor | 1 (DC) | 24 | 120 | 1.0 | 10.00 | 5 | 5.00 | 0.60 | NORMAL | 0.00 |
| A02 | Pompa Air 1 Fasa | 2 (AC 1 Fasa) | 220 | 880 | 0.8 | 6.00 | 4 | 5.00 | 3.52 | WARNING | 0.00 |
| A03 | Motor Induksi 3 Fasa | 3 (AC 3 Fasa) | 380 | 3000 | 0.8 | 5.00 | 6 | 5.70 | 18.00 | OVERLOAD | 0.70 |
| A04 | Pemanas Listrik Industri | 2 (AC 1 Fasa) | 220 | 1100 | 1.0 | 4.00 | 3 | 5.00 | 3.30 | OVERLOAD | 1.00 |

**Catatan koreksi matematis:** pada dokumen PDF asli terdapat typo perhitungan `A04` (`= 4,00` dan `= 1,25%`). Nilai yang benar dan konsisten:

- Arus Aktual `A04` $= 1100 / (220 \times 1.0) = 5.00\text{ A}$
- Persentase Beban `A04` $= (5.00 / 4.00) \times 100\% = 125\%$
- Kelebihan Arus `A04` $= 5.00 - 4.00 = 1.00\text{ A}$
- Arus Aktual `A03` $= 3000 / (\sqrt{3} \times 380 \times 0.8) \approx 5.70\text{ A}$

### Hasil Rekapitulasi yang Diharapkan

```text
MONITORING BEBAN LISTRIK PERALATAN LABORATORIUM
Kode  | Nama Peralatan            | Jenis Alat | Lama Operasi | Arus Aktual (A) | Energi(kWh) | Status
A01   | Motor DC Conveyor         | DC         | 5            | 5.00            | 0.60        | NORMAL
A02   | Pompa Air 1 Fasa          | AC 1 Fasa  | 4            | 5.00            | 3.52        | WARNING
A03   | Motor Induksi 3 Fasa      | AC 3 Fasa  | 6            | 5.70            | 18.00       | OVERLOAD
A04   | Pemanas Listrik Industri  | AC 1 Fasa  | 3            | 5.00            | 3.30        | OVERLOAD

Total Konsumsi Energi: 25.42 kWh
Total Kelebihan Arus: 1.70
Jumlah Peralatan:
NORMAL: 1
WARNING: 1
OVERLOAD: 2

Konsumsi Energi Terbesar:
Kode alat: A03
Nama alat: Motor Induksi 3 Fasa
Lama Operasi : 6
Energi: 18.00 kWh
```

---

## Catatan Implementasi

1. **Header sebagai kontrak:** setiap header memuat deklarasi struct, konstanta, dan prototipe fungsi beserta komentar I.S./F.S. Implementasi (`*_body.c`) harus mengikuti kontrak tersebut.
2. **Pass by pointer untuk perubahan data:** fungsi yang mengubah nilai menggunakan pointer (`AlatListrik *`, `Rekapitulasi *`, `int *`), sedangkan fungsi pembacaan memakai `const` pada array input.
3. **Kapasitas maksimum:** `MAX_ALAT = 20`; penambahan ke array dijaga oleh `tambahAlatKeDaftar` melalui pengecekan `*jumlah_data < max_kapasitas`.
4. **Kode alat:** `generateKodeAlat` menyediakan kode otomatis berformat `A01`, `A02`, dst., sementara implementasi `inputDataAlat` perlu tetap menerima input manual sesuai contoh I/O dengan syarat tidak kosong.
5. **Exact match pesan error:** teks pesan error pada validasi jumlah alat, pilihan menu, dan data alat harus sama persis dengan spesifikasi (termasuk tanda baca dan baris baru `\n`).
6. **Penanganan input tidak valid:** `bacaJumlahAlat` dan `bacaPilihanMenu` mengulang pembacaan hingga valid; `inputDataAlat` mengulang pengisian data alat hingga valid.
7. **Format tampilan:** `cetakLaporanMonitoring` menggunakan lebar kolom `printf` (`%-6s`, `%-26s`, dll.) dan presisi dua desimal untuk nilai arus dan energi.
8. **Tipe `boolean`:** `boolean.h` perlu menyediakan `typedef`/`enum` boolean serta konstanta `true` dan `false` agar header `alat` dan `ui` dapat dikompilasi.

---

## Status Implementasi Repositori

| Komponen | Lokasi | Status |
| :--- | :--- | :--- |
| Spesifikasi teknis | `SPEC.md` | Tersedia |
| Header modul alat | `src/alat/alat_listrik_header.h` | Tersedia |
| Header modul monitoring | `src/lab_monitoring/lab_monitoring_header.h` | Tersedia |
| Implementasi modul monitoring | `src/lab_monitoring/lab_monitoring_body.c` | Tersedia |
| Header modul UI | `src/ui/ui_helper_header.h` | Tersedia |
| Tipe boolean | `src/alat/boolean.h` | Belum tersedia |
| Implementasi modul alat | body modul `alat` | Belum tersedia |
| Implementasi modul UI | body modul `ui` | Belum tersedia |
| Program utama | `src/main.c` | Kosong |
| Dokumentasi proyek | `README.md` | Tersedia |
