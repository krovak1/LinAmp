#!/usr/bin/env python3
"""Build original Mussel Modern WAL, using only the Python standard library."""
import struct, zlib, zipfile, pathlib, sys
from xml.sax.saxutils import escape

def png(w,h,fn):
    def chunk(t,d):
        return struct.pack(">I",len(d))+t+d+struct.pack(">I",zlib.crc32(t+d)&0xffffffff)
    raw=b"".join(b"\0"+bytes(v for x in range(w) for v in fn(x,y)) for y in range(h))
    return b"\x89PNG\r\n\x1a\n"+chunk(b"IHDR",struct.pack(">IIBBBBB",w,h,8,6,0,0,0))+chunk(b"IDAT",zlib.compress(raw))+chunk(b"IEND",b"")

def panel(x,y):
    if (x<18 or x>=502) and (y<18 or y>=202):
        cx=18 if x<18 else 501; cy=18 if y<18 else 201
        if (x-cx)**2+(y-cy)**2>18**2: return (0,0,0,0)
    if 18<x<502 and 42<y<116: return (255,255,255,255)
    return (244-int(8*y/220),242-int(9*y/220),248,255)

def button(kind,active=False):
    def pixel(x,y):
        c=(61,74,143,255) if active else (236,233,244,255)
        ink=(255,255,255,255) if active else (61,74,143,255)
        if (x-20)**2+(y-20)**2>19**2: return (0,0,0,0)
        X=x-20; Y=y-20
        on= (abs(Y)<=9 and -6<=X<=9-abs(Y)*1.5) if kind=="play" else (abs(Y)<=8 and (abs(X-5)<=2 or abs(X+5)<=2)) if kind=="pause" else (abs(X)<=7 and abs(Y)<=7) if kind=="stop" else (abs(Y)<=8 and ((-7<=X<=5-abs(Y)) or 7<=X<=9)) if kind=="next" else (abs(Y)<=8 and ((-5+abs(Y)<=X<=7) or -9<=X<=-7))
        return ink if on else c
    return png(40,40,pixel)

assets={"panel.png":png(520,220,panel)}
for name in ("prev","play","pause","stop","next"):
    assets[name+".png"]=button(name,name=="play")
    assets[name+"-down.png"]=button(name,True)
elements="".join(f'<bitmap id="{escape(n[:-4])}" file="{escape(n)}"/>' for n in assets)
buttons="".join(f'<button id="{n}" x="{140+i*48}" y="132" w="40" h="40" image="{n}" downimage="{n}-down" action="{n.upper()}"/>' for i,n in enumerate(("prev","play","pause","stop","next")))
xml=f'''<?xml version="1.0" encoding="UTF-8"?>
<WinampAbstractionLayer version="1.0">
<skininfo><name>Mussel Modern</name><version>1.0</version><author>LinAmp</author></skininfo>
<elements>{elements}</elements>
<container id="main" name="Mussel Modern" default_visible="1">
<layout id="normal" w="520" h="220">
<layer id="background" image="panel" x="0" y="0" w="520" h="220"/>
<text id="brand" x="22" y="12" w="300" h="24" text="LINAMP  /  MUSSEL" color="61,74,143" fontsize="16"/>
<text id="track" x="30" y="55" w="460" h="26" display="songtitle" color="28,30,53" fontsize="18"/>
<text id="time" x="30" y="87" w="180" h="20" display="time" color="61,74,143" fontsize="14"/>
{buttons}
</layout></container></WinampAbstractionLayer>'''
out=pathlib.Path(sys.argv[1] if len(sys.argv)>1 else "Mussel-Modern.wal")
with zipfile.ZipFile(out,"w",zipfile.ZIP_DEFLATED) as z:
    z.writestr("skin.xml",xml)
    for name,data in assets.items(): z.writestr(name,data)
print(out)
