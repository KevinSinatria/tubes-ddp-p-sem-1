# Spesifikasi Tugas Besar: Aplikasi Monitoring dan Evaluasi Beban Listrik Laboratorium

_(Electrical Laboratory Energy Monitoring System)_

Dokumen ini berisi spesifikasi teknis lengkap, struktur data, aturan bisnis, rumus komputasi, validasi, dan format I/O yang dirancang agar mudah diimplementasikan oleh AI Agent.

---

## 1. Deskripsi Umum & Tujuan

Membangun aplikasi berbasis CLI (Command Line Interface) menggunakan pendekatan **modular** dan struktur data **array of record** untuk membantu laboran mencatat, menghitung, mengevaluasi, dan merekapitulasi penggunaan peralatan listrik di laboratorium (maksimal **20** alat).

### Kemampuan Utama Program:

1. Mencatat data peralatan listrik (dengan kapasitas maksimal $N \in [1, 20]$).
2. Memvalidasi seluruh input dari pengguna.
3. Menghitung arus listrik aktual berdasarkan jenis beban kelistrikan (DC, AC 1 Fasa, AC 3 Fasa).
4. Menghitung konsumsi energi (kWh) setiap peralatan.
5. Menentukan status pembebanan peralatan (`NORMAL`, `WARNING`, `OVERLOAD`).
6. Menghitung kelebihan arus listrik khusus untuk alat berstatus `OVERLOAD`.
7. Melakukan rekapitulasi data (total energi, total kelebihan arus, jumlah alat per status, dan alat dengan konsumsi energi terbesar).
8. Menampilkan hasil perhitungan dan rekapitulasi melalui modul terpisah.

---

## 2. Struktur Data (Array of Record)

Seluruh data kelistrikan harus disimpan dalam struktur data **Array of Record** (maksimal elemen: `20`).

### Definisi Record (`AlatListrik`):

| Field            | Tipe Data            | Keterangan                                                                                                        |
| :--------------- | :------------------- | :---------------------------------------------------------------------------------------------------------------- |
| `kode`           | String               | Kode unik alat (contoh: `A01`, `A02`). Dapat diinput manual atau digenerate otomatis (lihat catatan di bagian 4). |
| `nama`           | String               | Nama peralatan listrik.                                                                                           |
| `jenis`          | Integer              | Kode jenis kelistrikan (`1`: DC, `2`: AC 1 Fasa, `3`: AC 3 Fasa).                                                 |
| `tegangan`       | Float/Real           | Tegangan kerja $V$ dalam satuan Volt (V).                                                                         |
| `daya`           | Float/Real           | Daya aktif masukan $P$ dalam satuan Watt (W).                                                                     |
| `faktor_daya`    | Float/Real           | Faktor daya ($PF$).                                                                                               |
| `arus_maks`      | Float/Real           | Arus maksimum yang diizinkan dalam satuan Ampere (A).                                                             |
| `lama_operasi`   | Float/Real / Integer | Durasi penggunaan alat dalam satuan Jam.                                                                          |
| `arus_aktual`    | Float/Real           | _(Hasil Komputasi)_ Arus listrik aktual dalam satuan Ampere (A).                                                  |
| `energi`         | Float/Real           | _(Hasil Komputasi)_ Konsumsi energi dalam satuan kWh.                                                             |
| `kelebihan_arus` | Float/Real           | _(Hasil Komputasi)_ Selisih arus jika `OVERLOAD`, jika tidak maka `0`.                                            |
| `status`         | String               | _(Hasil Komputasi)_ Status pembebanan: `"NORMAL"`, `"WARNING"`, atau `"OVERLOAD"`.                                |

---

## 3. Jenis Kelistrikan & Rumus Komputasi

Seluruh peralatan diasumsikan beroperasi pada kondisi stabil selama waktu penggunaan.

### A. Tabel Jenis Peralatan

| Kode | Jenis Peralatan | Karakteristik                                                          |
| :--: | :-------------- | :--------------------------------------------------------------------- |
| `1`  | Beban DC        | Menggunakan tegangan dan arus DC                                       |
| `2`  | Beban AC 1 Fasa | Menggunakan tegangan AC dan faktor daya                                |
| `3`  | Beban AC 3 Fasa | Menggunakan tegangan antar-fasa (diasumsikan seimbang) dan faktor daya |

- **Beban DC (`jenis == 1`):**

  $$
  I = \frac{P}{V}
  $$

- **Beban AC 1 Fasa (`jenis == 2`):**

  $$
  I = \frac{P}{V \times PF}
  $$

- **Beban AC 3 Fasa (`jenis == 3`):**

  $$
  I = \frac{P}{\sqrt{3} \times V \times PF}
  $$

Dinyatakan dalam satuan **kWh**:

$$
Energi = \frac{Daya \times LamaOperasi}{1000}
$$

### D. Rumus Evaluasi Pembebanan & Status

1. **Persentase Beban:**

   $$
   PersentaseBeban = \frac{ArusAktual}{ArusMaksimum} \times 100\%
   $$

2. **Penentuan Status:**
   - `NORMAL`: jika $PersentaseBeban < 80\%$
   - `WARNING`: jika $80\% \le PersentaseBeban \le 100\%$
   - `OVERLOAD`: jika $PersentaseBeban > 100\%$
3. **Kelebihan Arus:**
   - Jika status adalah `OVERLOAD`:

     $$
     KelebihanArus = ArusAktual - ArusMaksimum
     $$

   - Jika status `NORMAL` atau `WARNING`:

     $$
     KelebihanArus = 0
     $$

### E. Rumus Rekapitulasi

- **Total Konsumsi Energi:**

  $$
  TotalEnergi = \sum_{i=1}^{N} Energi_i
  $$

- **Total Kelebihan Arus** (hanya menjumlahkan alat berstatus `OVERLOAD`):

  $$
  TotalKelebihanArus = \sum_{i=1}^{N} KelebihanArus_i
  $$

- **Jumlah Peralatan per Status:** Menghitung frekuensi kemunculan `"NORMAL"`, `"WARNING"`, dan `"OVERLOAD"`.
- **Konsumsi Energi Terbesar:** Mencari elemen dengan nilai `energi` maksimum dan mengambil informasi: `kode`, `nama`, `lama_operasi`, dan `energi`.

---

## 4. Aturan Validasi Input & Pesan Error

| Tahapan                     | Aturan Validasi                                                                                                                                                           | Pesan Error (Exact Match)                                                      | Aksi Jika Gagal                                  |
| :-------------------------- | :------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | :----------------------------------------------------------------------------- | :----------------------------------------------- |
| **Input Jumlah Alat ($N$)** | $1 \le N \le 20$                                                                                                                                                          | `"Jumlah peralatan tidak valid! Masukkan jumlah peralatan antara 1 sampai 20"` | Minta input ulang $N$ sampai valid.              |
| **Input Pilihan Menu**      | Hanya boleh `1`, `2`, atau `3`                                                                                                                                            | `"nilai opsi menu tidak valid, masukan nilai 1, 2 atau 3."`                    | Minta input ulang opsi menu sampai valid.        |
| **Input Data Alat**         | • `kode` dan `nama` tidak boleh kosong.<br>• `jenis` hanya boleh `1`, `2`, atau `3`.<br>• `tegangan`, `daya`, `faktor_daya`, `arus_maks`, dan `lama_operasi` harus $> 0$. | `"Data penggunaan alat kelistrikan tidak valid!\nUlangi pengisian data."`      | Minta pengguna mengisi ulang data alat tersebut. |

> **Catatan Implementasi `kode` Alat:** Pada spesifikasi fitur disebutkan kode alat dapat unik secara otomatis (mis. `A01`, `A02`), namun pada contoh I/O pengguna mengetikkan `Kode Alat: A04` secara manual. AI Agent dapat mendukung input manual sesuai contoh I/O sekaligus memastikan tidak kosong.

---

## 5. Arsitektur Modular & Alur Program Utama

Program harus dibagi menjadi beberapa modul/fungsi/prosedur terpisah:

1. **Modul Input & Validasi Data:** Meminta dan memvalidasi data peralatan baru.
2. **Modul Komputasi:** Menghitung arus aktual, energi, persentase beban, status, dan kelebihan arus untuk alat baru.
3. **Modul Rekapitulasi:** Memperbarui total energi, total kelebihan arus, jumlah alat per status, dan alat dengan energi terbesar.
4. **Modul Tampilan Laporan (`Cetak Data`):** Menampilkan tabel seluruh alat dan hasil rekapitulasi.
5. **Program Utama (Main):** Mengatur inisialisasi $N$ dan perulangan menu utama.

### Alur Menu Utama:

1. Tampilkan header dan tabel referensi **Jenis Kelistrikan**.
2. Minta input jumlah peralatan $N$ ($1 \le N \le 20$).
3. Masuk ke loop menu:
   - **`1. Input Data`**:
     - Meminta input data penggunaan alat kelistrikan.
     - Memvalidasi data.
     - Jika valid: tambahkan ke _array of record_, jalankan **Modul Komputasi**, lalu jalankan **Modul Rekapitulasi**.
   - **`2. Cetak Data`**:
     - Panggil **Modul Tampilan Laporan** untuk menampilkan tabel alat dan ringkasan rekapitulasi.
   - **`3. Keluar Program`**:
     - Menampilkan `"Program selesai."` dan menghentikan program.

---

## 6. Data Uji (Test Case) & Contoh Referensi

### Tabel Data Simulasi:

| Kode | Nama Alat                | Jenis         | Tegangan (V) | Daya (W) | PF  | Arus Maks (A) | Lama (Jam) | Arus Aktual (A) | Energi (kWh) | Status   | Kelebihan Arus |
| :--- | :----------------------- | :------------ | :----------: | :------: | :-: | :-----------: | :--------: | :-------------: | :----------: | :------- | :------------: |
| A01  | Motor DC Conveyor        | 1 (DC)        |      24      |   120    | 1.0 |     10.00     |     5      |      5.00       |     0.60     | NORMAL   |      0.00      |
| A02  | Pompa Air 1 Fasa         | 2 (AC 1 Fasa) |     220      |   880    | 0.8 |     6.00      |     4      |      5.00       |     3.52     | WARNING  |      0.00      |
| A03  | Motor Induksi 3 Fasa     | 3 (AC 3 Fasa) |     380      |   3000   | 0.8 |     5.00      |     6      |      5.70       |    18.00     | OVERLOAD |      0.70      |
| A04  | Pemanas Listrik Industri | 2 (AC 1 Fasa) |     220      |   1100   | 1.0 |     4.00      |     3      |      5.00       |     3.30     | OVERLOAD |      1.00      |

### Catatan Koreksi Matematis untuk AI Agent:

Pada dokumen PDF asli (halaman 2) terdapat sedikit kesalahan ketik (_typo_) pada rincian perhitungan manual untuk `A04`, yaitu tertulis `= 4,00` dan `= 1,25%`. Nilai yang **benar secara matematis** dan konsisten dengan tabel serta rekapitulasi adalah:

- Arus Aktual `A04` $= 1100 / (220 \times 1.0) = \mathbf{5.00\text{ A}}$
- Persentase Beban `A04` $= (5.00 / 4.00) \times 100\% = \mathbf{125\%}$
- Kelebihan Arus `A04` $= 5.00 - 4.00 = \mathbf{1.00\text{ A}}$
- Arus Aktual `A03` $= 3000 / (\sqrt{3} \times 380 \times 0.8) \approx \mathbf{5.70\text{ A}}$

### Hasil Rekapitulasi yang Diharapkan (dari Test Case di atas):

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
