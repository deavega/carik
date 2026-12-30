"""Ikon garis + cakram sudut, digambar vektor -> A8"""
import cairocffi as C, numpy as np, math
RAD=(3,4,6,8,11)
def surf(w,h,fn,lw=1.6):
    s=C.ImageSurface(C.FORMAT_A8,w,h);c=C.Context(s);c.set_line_width(lw);c.set_line_cap(C.LINE_CAP_ROUND);c.set_line_join(C.LINE_JOIN_ROUND);fn(c);s.flush()
    return np.frombuffer(s.get_data(),np.uint8).reshape(h,s.get_stride())[:,:w].copy()
def P(c,p,close=False,fill=False):
    c.move_to(*p[0]);[c.line_to(*q) for q in p[1:]]
    if close:c.close_path()
    if fill:c.fill_preserve()
    c.stroke()
def rr(c,x,y,w,h,r):
    c.new_sub_path();c.arc(x+w-r,y+r,r,-math.pi/2,0);c.arc(x+w-r,y+h-r,r,0,math.pi/2);c.arc(x+r,y+h-r,r,math.pi/2,math.pi);c.arc(x+r,y+r,r,math.pi,1.5*math.pi);c.close_path()
def cek(c):c.set_line_width(2);P(c,[(4,8.4),(7,11.2),(12,5)])
def bulat(c):c.arc(8,8,6.2,0,7);c.stroke()
def bulatf(c):c.arc(8,8,7,0,7);c.fill()
def bintang(c):
    p=[(8+(6.4 if i%2==0 else 2.9)*math.sin(i*math.pi/5),8.4-(6.4 if i%2==0 else 2.9)*math.cos(i*math.pi/5)) for i in range(10)];c.set_line_width(1);P(c,p,True,True)
def ulang(c):
    c.arc(8,8,5,-2.6,.2);c.stroke();c.arc(8,8,5,.54,3.34);c.stroke();P(c,[(3.2,2.6),(3.6,5.8),(6.6,5)]);P(c,[(12.8,13.4),(12.4,10.2),(9.4,11)])
def jam(c):c.arc(8,8,5.8,0,7);c.stroke();P(c,[(8,4.8),(8,8),(10.4,9.6)])
def kal(c):rr(c,2.4,3.4,11.2,10.2,2);c.stroke();P(c,[(2.8,6.8),(13.2,6.8)]);P(c,[(5.4,2),(5.4,4.4)]);P(c,[(10.6,2),(10.6,4.4)])
def catat(c):rr(c,3,2.4,10,11.2,2);c.stroke();P(c,[(5.6,6),(10.4,6)]);P(c,[(5.6,9),(8.8,9)])
def surya(c):
    c.arc(8,8,2.9,0,7);c.stroke()
    for i in range(8):a=i*math.pi/4;P(c,[(8+5.2*math.cos(a),8+5.2*math.sin(a)),(8+6.5*math.cos(a),8+6.5*math.sin(a))])
def daftar(c):
    for y in(4,8,12):P(c,[(6.8,y),(13.4,y)]);c.arc(3.2,y,1.1,0,7);c.fill()
def semat(c):P(c,[(5.4,2.4),(10.6,2.4),(9.8,6.4),(12,9.2),(4,9.2),(6.2,6.4)],True,True);P(c,[(8,9.4),(8,13.8)])
def sampah(c):P(c,[(3,4.4),(13,4.4)]);P(c,[(6.2,4.2),(6.6,2.4),(9.4,2.4),(9.8,4.2)]);P(c,[(4.4,4.6),(5,13.6),(11,13.6),(11.6,4.6)])
def tambah(c):c.set_line_width(2);P(c,[(8,3.4),(8,12.6)]);P(c,[(3.4,8),(12.6,8)])
def shift(c):P(c,[(8,2.6),(13,8),(10.2,8),(10.2,13),(5.8,13),(5.8,8),(3,8)],True)
def shiftf(c):P(c,[(8,2.6),(13,8),(10.2,8),(10.2,13),(5.8,13),(5.8,8),(3,8)],True,True)
def enter(c):P(c,[(13,3.6),(13,9),(3.4,9)]);P(c,[(6.4,6),(3.4,9),(6.4,12)])
def hapus(c):P(c,[(1.6,8),(5.4,3.6),(14,3.6),(14,12.4),(5.4,12.4)],True);P(c,[(8,6.2),(11.4,9.8)]);P(c,[(11.4,6.2),(8,9.8)])
def spasi(c):P(c,[(2.4,7),(2.4,10.6),(13.6,10.6),(13.6,7)])
def tema(c):c.arc(8,8,5.6,0,7);c.stroke();c.arc(8,8,5.6,-math.pi/2,math.pi/2);c.fill()
def info(c):c.arc(8,8,5.8,0,7);c.stroke();P(c,[(8,7.4),(8,11)]);c.arc(8,5,.9,0,7);c.fill()
def pena(c):P(c,[(3,13),(3.7,10),(10.6,3.1),(12.9,5.4),(6,12.3)],True);P(c,[(9,4.8),(11.2,7)])
def label(c):P(c,[(2.6,3),(8,3),(13.4,8.4),(8.4,13.4),(2.6,7.8)],True);c.arc(5.4,5.6,.9,0,7);c.fill()
def ring(f):
    def g(c):c.set_line_width(1.1);c.arc(7,7,6.2,0,7);c.stroke();c.set_line_width(1.4);f(c)
    return g
B={'BX':lambda c:(P(c,[(4.6,4.6),(9.4,9.4)]),P(c,[(9.4,4.6),(4.6,9.4)])),'BO':lambda c:(c.arc(7,7,3.1,0,7),c.stroke()),'BS':lambda c:P(c,[(4.5,4.5),(9.5,4.5),(9.5,9.5),(4.5,9.5)],True),'BT':lambda c:P(c,[(7,3.8),(10.2,9.2),(3.8,9.2)],True)}
IC=[(k.upper(),16,16,f) for k,f in dict(cek=cek,bulat=bulat,bulatf=bulatf,bintang=bintang,ulang=ulang,jam=jam,kal=kal,catat=catat,surya=surya,daftar=daftar,semat=semat,sampah=sampah,tambah=tambah,shift=shift,shiftf=shiftf,enter=enter,hapus=hapus,spasi=spasi,tema=tema,info=info,pena=pena,label=label).items()]
IC+=[(k,14,14,ring(f)) for k,f in B.items()]
IC+=[('KIRI',8,12,lambda c:P(c,[(5.6,2.4),(2,6),(5.6,9.6)])),('KANAN',8,12,lambda c:P(c,[(2.4,2.4),(6,6),(2.4,9.6)])),('TITIK',6,6,lambda c:(c.arc(3,3,2.4,0,7),c.fill()))]
IC+=[(f'D{r}',2*r,2*r,(lambda r:lambda c:(c.arc(r,r,r,0,7),c.fill()))(r)) for r in RAD]
def build(W=128,H=128):
    A=np.zeros((H,W),np.uint8);x=y=rh=0;h=['enum { '+', '.join('IC_'+i[0] for i in IC)+', IC_N };','static const unsigned char IC_R[IC_N][4] = {']
    for n,w,hh,f in IC:
        if x+w+1>W:x=0;y+=rh+1;rh=0
        A[y:y+hh,x:x+w]=surf(w,hh,f);h.append(f'  {{{x},{y},{w},{hh}}},');x+=w+1;rh=max(rh,hh)
    assert y+rh<=H,(y,rh);h.append('};');return A,h
