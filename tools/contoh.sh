# isi folder contoh $1
rm -rf "$1"; mkdir -p "$1/catatan"; cat > "$1/tugas.txt" <<'X'
[ ] Kirim laporan pemantauan risiko | 2026-12-28 | penting | @Kerja
[ ] Siapkan bahan rapat dashboard | 2026-12-30 | penting | @Kerja
[x] Balas surat undangan | 2026-12-30 | @Kerja | selesai 2026-12-30
[ ] Beli galon dan deterjen | 2026-12-30 | @Belanja
[ ] Bayar tagihan internet | 2027-01-02 | @Rumah | tiap bulan
[ ] Baca buku 20 halaman | 2026-12-30 | @Ide | tiap hari
[ ] Servis motor | penting | @Rumah
[ ] Ide aplikasi PSP berikutnya | @Ide
[x] Cadangkan data PSP | @Umum | selesai 2026-12-29
X
cat > "$1/agenda.txt" <<'X'
2026-12-30 09.00-10.30 | Apel dan arahan pimpinan | @Kerja
2026-12-30 14.00-15.30 | Rapat dashboard pemeringkat | @Kerja
2026-12-30 16.00-17.00 | Bimbingan staf pelaksana | @Kerja
2026-12-31 | Akhir tahun bersama keluarga | @Rumah
2027-01-04 08.30-09.30 | Rapat mingguan | @Kerja | tiap minggu
2027-01-08 11.45-12.45 | Salat Jumat | @Ibadah | tiap minggu
2027-01-15 | Tenggat pajak kendaraan | @Rumah | tiap tahun
X
i=0; while IFS='~' read -r a b; do i=$((i+1)); printf "$a\n$b" > "$1/catatan/2026122$i-080000.txt"; touch -d "2026-12-2$i 08:00" "$1/catatan/2026122$i-080000.txt"; done <<'X'
Belanja mingguan~- Beras 5 kg\n- Telur satu tray\n- Kopi bubuk\n- Sabun cuci\n
Ide novel~Seorang penjaga mercusuar menemukan buku harian yang ditulis dengan tangannya sendiri, bertanggal tahun depan.\n\nLatar: pulau kecil di utara Karimunjawa.
Notulen rapat~1. Data rating diperbarui tiap Senin.\n2. Uji coba dashboard bulan Januari.\n3. Nota dinas disusun minggu ini.
Resep nasi goreng~Bawang merah, bawang putih, cabai, terasi sedikit, kecap manis.
Setelan PSP~Plugin aktif: cwcheat, wpa2psp.\nCadangkan folder PSP sebelum mengganti apa pun.
Kutipan~Menulis sedikit setiap hari lebih baik daripada menunggu waktu luang.
Daftar bacaan~- Forecasting: Principles and Practice\n- Laut Bercerita\n- Thinking, Fast and Slow
X
printf 'tema=0\nsaran=1\ndaftar=Umum,Kerja,Rumah,Belanja,Ide,Ibadah\ncatatan=20261222-080000.txt|1|1\ncatatan=20261223-080000.txt|0|0\ncatatan=20261221-080000.txt|2|0\ncatatan=20261224-080000.txt|3|0\ncatatan=20261225-080000.txt|4|0\ncatatan=20261226-080000.txt|5|0\ncatatan=20261227-080000.txt|1|0\n' > "$1/atur.txt"
