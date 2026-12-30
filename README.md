# Carik: catatan, tugas, kalender, dan agenda untuk PSP

**Dibuat oleh Dea Avega Editya. Dikembangkan dengan model Claude Opus 5.6.**

![Sampul Carik](docs/sampul.png)

![Tampilan Carik](docs/tampilan.png)

Untuk PSP Go dan semua PSP lain dengan custom firmware. Satu berkas `EBOOT.PBP`, tanpa internet.

- **Hari ini**: agenda, tugas terlambat, tugas hari ini, dan 7 hari ke depan dalam satu layar.
- **Kalender**: tampilan bulan, agenda per tanggal, hari libur nasional dan cuti bersama 2027 (SKB 3 Menteri).
- **Tugas**: centang, tenggat, penting, enam daftar berwarna, pengulangan (harian, hari kerja, mingguan, bulanan, tahunan).
- **Catatan**: kartu pastel, bisa disematkan, tersimpan otomatis saat menulis.
- **Saran kata** bahasa Indonesia saat mengetik.
- Tema Langit, Mint, Lavender, Persik, Lemon, dan Gelap.

## Pasang

1. Unduh `Carik-PSP.zip` dari [Releases](https://github.com/deavega/carik/releases/latest), lalu ekstrak.
2. Sambungkan PSP lewat USB dan salin folder `Carik` ke `PSP/GAME/` (di PSP Go: penyimpanan sistem `ef0:` atau M2 `ms0:`).

```text
PSP/
└── GAME/
    └── Carik/
        └── EBOOT.PBP
```

3. Buka dari Game → Penyimpanan.

**Di menu EXTRAS** (pilihan lain, khusus ARK-4; jalurnya dari kode sumber ARK-4, belum diuji di alat): salin isi folder `Carik` ke `PSP/APP/CUSTOM/`, sehingga ada `PSP/APP/CUSTOM/EBOOT.PBP`, lalu mulai ulang XMB. Muncul sebagai "Custom App", dan hanya ada satu tempat.

Data disimpan di folder yang sama dengan `EBOOT.PBP`, jadi kalau pindah tempat, pindahkan seluruh isi foldernya.

Memperbarui: timpa `EBOOT.PBP` saja, data tetap ada.

## Tombol

| Layar | Tombol |
|---|---|
| Semua tab | L/R pindah tab, □ buat baru, △ rincian, START setelan |
| Hari ini | X centang tugas atau buka agenda, □ tugas baru, SELECT agenda baru |
| Kalender | D-pad pilih tanggal, analog ganti bulan, X masuk ke daftar, □ agenda baru, SELECT kembali ke hari ini |
| Tugas | ◀ ▶ saring menurut daftar, X centang |
| Menulis | X ketik, □ hapus, △ spasi, R pakai saran pertama, L huruf besar, SELECT angka/simbol, analog gerakkan kursor, O atau START simpan dan keluar |

## Berkas

Semuanya teks biasa, bisa diubah di komputer selagi Carik tidak terbuka:

```text
tugas.txt      [ ] Bayar internet | 2027-01-02 | penting | @Rumah | tiap bulan
agenda.txt     2027-01-04 08.30-09.30 | Rapat mingguan | @Kerja | tiap minggu
catatan/*.txt  satu berkas satu catatan, baris pertama = judul
libur.txt      (buat sendiri bila perlu) 2028-01-01 Tahun Baru   atau   2028-01-03 cuti Nama
```

Batas: 600 tugas dan agenda (judul 159 huruf), 300 catatan (16 KB per catatan). Versi lama `tugas.txt` dan `agenda.txt` disimpan sebagai `.bak` pada penyimpanan pertama tiap kali Carik dibuka.

PSP tidak bisa membunyikan alarm saat aplikasi tertutup. Pengingat agenda hanya muncul di layar selama Carik terbuka.

## Membangun

`python3 tools/aset.py && python3 tools/sampul.py && make` dengan [pspdev](https://github.com/pspdev/pspdev). `tools/lihat.sh` menjalankan simulator di komputer.

## Sumber

Huruf Inter dan Poppins (SIL OFL 1.1). Saran kata diolah dari [wordfreq](https://github.com/rspeer/wordfreq) oleh Robyn Speer (data CC BY-SA 4.0); `tools/kata.txt` mengikuti lisensi yang sama.
