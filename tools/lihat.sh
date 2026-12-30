# lihat.sh "skrip" : bangun simulator, jalankan pada folder data /tmp/d, gabung tangkapan ke /tmp/m.png
cd "$(dirname "$0")/.."; gcc -g -O1 -fsanitize=address,undefined -Wall -Wno-misleading-indentation -Wno-format-truncation -Isrc -o /tmp/host src/host.c src/app.c src/aset.c 2>&1 | grep -E "error|warning"
mkdir -p /tmp/o; rm -f /tmp/o/*; echo "$1" | /tmp/host ${DATA:-/tmp/d} /tmp/o "${JAM:-2026-12-30 14:35}" 2>&1 | head -40; cd /tmp/o; montage $(ls *.ppm) -tile 2x -geometry +4+4 -background '#555' /tmp/m.png
