"""Ikon XMB (144x80) dan sampul (480x272), digambar vektor 4x lalu diperkecil"""
import cairocffi as C, math, os
from PIL import Image
os.chdir(os.path.dirname(os.path.abspath(__file__)))
def hx(h,a=1):return((h>>16&255)/255,(h>>8&255)/255,(h&255)/255,a)
def rr(c,x,y,w,h,r):
    c.new_sub_path();c.arc(x+w-r,y+r,r,-math.pi/2,0);c.arc(x+w-r,y+h-r,r,0,math.pi/2);c.arc(x+r,y+h-r,r,math.pi/2,math.pi);c.arc(x+r,y+r,r,math.pi,1.5*math.pi);c.close_path()
def grad(c,x0,y0,x1,y1,st):
    g=C.LinearGradient(x0,y0,x1,y1);[g.add_color_stop_rgba(p,*hx(h)) for p,h in st];c.set_source(g)
def kartu(c,x,y,w,h,r,col,sud=0,sh=1):
    c.save();c.translate(x+w/2,y+h/2);c.rotate(sud);c.translate(-w/2,-h/2)
    for i in range(10):rr(c,-i*.7*sh,(-i*.7+5)*sh,w+i*1.4*sh,h+i*1.4*sh,r+i*.7*sh);c.set_source_rgba(*hx(0x1B3C66,.018));c.fill()
    rr(c,0,0,w,h,r);c.set_source_rgba(*hx(col));c.fill()
def garis(c,x,y,w,h,col,a=1):rr(c,x,y,w,h,h/2);c.set_source_rgba(*hx(col,a));c.fill()
def cek(c,x,y,r,col,on=True):
    c.arc(x,y,r,0,7)
    if on:
        c.set_source_rgba(*hx(col));c.fill();c.set_source_rgba(1,1,1,1);c.set_line_width(r*.32);c.set_line_cap(1);c.set_line_join(1);c.move_to(x-r*.42,y+r*.04);c.line_to(x-r*.1,y+r*.36);c.line_to(x+r*.46,y-r*.32);c.stroke()
    else:c.set_source_rgba(*hx(col));c.set_line_width(r*.26);c.stroke()
def buat(w,h,f,o):
    s=C.ImageSurface(C.FORMAT_ARGB32,w*4,h*4);c=C.Context(s);c.scale(4,4);f(c);s.write_to_png('/tmp/x.png');im=Image.open('/tmp/x.png').convert('RGB').resize((w,h),Image.LANCZOS)
    im.save(o,optimize=True);print(o,os.path.getsize(o))
LATAR=[(0,0xBFE6FF),(.5,0xC9EBF5),(1,0xCBF3DF)]
def tumpuk(c,k=1):   # kartu catatan + kalender + daftar cek
    kartu(c,0,6,74,84,10,0xFFE48C,-.16);[garis(c,12,16+i*11,l,4,0x8A6A00,.38) for i,l in enumerate((38,46,30))];c.restore()
    kartu(c,96,2,78,84,10,0xD6C9FF,.13);garis(c,12,12,34,5,0x5F43B0,.75)
    for r in range(4):
        for q in range(5):c.arc(15+q*12,31+r*12,3.1,0,7);c.set_source_rgba(*hx(0x5F43B0,1 if (r,q)==(1,2) else .28));c.fill()
    c.restore()
    kartu(c,40,18,98,92,12,0xFFFFFF)
    for i,(l,col,on) in enumerate(((52,0x2FA98A,1),(42,0x2F86CC,1),(48,0xE58A3C,0))):cek(c,20,22+i*24,7.5,col,on);garis(c,36,19.5+i*24,l,5,0x1F2A3C,.28 if on else .78)
    c.restore()
def pic(c):
    grad(c,0,0,480,272,LATAR);c.paint()
    for x,y,r,a in((430,30,150,.20),(120,290,190,.16)):
        g=C.RadialGradient(x,y,0,x,y,r);g.add_color_stop_rgba(0,1,1,1,a*3);g.add_color_stop_rgba(1,1,1,1,0);c.set_source(g);c.paint()
    c.save();c.translate(272,122);c.scale(1.04,1.04);tumpuk(c);c.restore()
def ico(c):
    grad(c,0,0,144,80,LATAR);c.paint();c.save();c.translate(8,15);c.scale(.47,.47);tumpuk(c);c.restore()
    c.select_font_face('Poppins',0,1);c.set_font_size(17);c.set_source_rgba(*hx(0x17324F));e=c.text_extents('Carik');c.move_to(93,46);
    c.show_text('Carik')
buat(480,272,pic,'../media/PIC1.PNG');buat(144,80,ico,'../media/ICON0.PNG')
