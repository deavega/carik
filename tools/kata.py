"""Daftar saran kata bahasa Indonesia, urut dari yang paling sering -> tools/kata.txt"""
from wordfreq import top_n_list,zipf_frequency as z
import re
BUANG=re.compile(r'orgasme|pelacur|seks|porno|bugil|telanjang|kontol|memek|ngentot|bangsat|anjing$|bajingan|jancuk|tolol|goblok|perkosa|sperma|payudara|bego$|sialan|brengsek|keparat|jablay|lonte|penis|vagina|bunuh|narkoba|bokep|mesum|ereksi|kampret')
ASING=set('the you and john cha choi bruce ken mario roger joo joon jose lisa enrique ferry gaga jonas dhani ashley adrian agnes zhang alonso cyrus dino raymond randy der dal toni leon marc josh jang kang kwon jung hyun'.split())
TAMBAH='rapat agenda tugas catatan belanja tenggat laporan paparan nota dinas surat undangan konsep bahan revisi lampiran presentasi email meeting deadline review zoom transfer download upload link file server budget anggaran pembiayaan utang obligasi sukuk lelang rating pemeringkat kredit investor risiko fiskal moneter kementerian keuangan direktorat subdit seksi pimpinan pelaksana sholat dzuhur ashar maghrib isya subuh pengajian galon deterjen sabun beras telur minyak gula kopi teh susu sayur bensin listrik pulsa internet cicilan tagihan paspor dokter imunisasi obat servis cuci setrika jemput antar arisan'.split()
W=[]
for x in top_n_list('id',30000):
    if not re.fullmatch('[a-z]{3,}',x) or BUANG.search(x) or x in ASING: continue
    if z(x,'en')-z(x,'id')<.3: W.append(x)
W=W[:10000]; K=W[:400]; r=[]
for x in K+TAMBAH+W[400:]:
    if x not in r[-0:] : r.append(x)
r=list(dict.fromkeys(r)); open(__file__.replace('kata.py','kata.txt'),'w').write('\n'.join(r)+'\n'); print(len(r),sum(len(x)+1 for x in r))
