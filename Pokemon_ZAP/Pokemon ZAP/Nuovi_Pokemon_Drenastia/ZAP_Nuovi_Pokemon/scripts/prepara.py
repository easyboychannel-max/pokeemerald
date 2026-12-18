from pathlib import Path
from PIL import Image, ImageOps
ROOT=Path(__file__).resolve().parents[1]
OUT=ROOT/'sprite_provvisori'; OUT.mkdir(exist_ok=True)
def clean(im):
 im=im.convert('RGBA'); p=im.load()
 for y in range(im.height):
  for x in range(im.width):
   r,g,b,a=p[x,y]
   if r>130 and b>110 and g<min(r,b)*0.55 and abs(r-b)<110: p[x,y]=(0,0,0,0)
 return im

def fit(im,size):
 im=im.crop(im.getbbox()); im.thumbnail((size-2,size-2),Image.Resampling.NEAREST)
 out=Image.new('RGBA',(size,size)); out.alpha_composite(im,((size-im.width)//2,size-im.height-1)); return out

def palette_pair(a,b):
 sheet=Image.new('RGB',(128,64)); sheet.paste(a.convert('RGB'),(0,0)); sheet.paste(b.convert('RGB'),(64,0)); q=sheet.quantize(colors=15); pal=q.getpalette()[:45]; base=Image.new('P',(1,1)); base.putpalette(pal+[0]*(768-len(pal)))
 def convert(im):
  rgb=im.convert('RGB').quantize(palette=base,dither=Image.Dither.NONE); out=Image.new('P',im.size); out.putpalette([255,0,255]+pal+[0]*(768-48)); out.putdata([0 if a==0 else min(15,i+1) for i,a in zip(rgb.getdata(),im.getchannel('A').getdata())]); out.info['transparency']=0; return out
 return convert(a),convert(b)
line=clean(Image.open(ROOT/'originali/linea_front.jpg')); w,h=line.size
# Separazione preliminare: rileva intervalli di colonne occupate.
alpha=line.getchannel('A'); occupied=[alpha.crop((x,0,x+1,h)).getbbox() is not None for x in range(w)]
# I JPEG possono lasciare residui: usare tre regioni manuali se necessario.
# Coordinate relative calibrate sul foglio originale.
regions=[(0,.31),(.31,.60),(.60,1)]
for i,name in enumerate(['gible','gabite','garchomp','mega']):
 front=clean(Image.open(ROOT/'originali/mega_front.jpg')) if i==3 else line.crop((int(w*regions[i][0]),0,int(w*regions[i][1]),h))
 back=clean(Image.open(ROOT/'originali'/f'{name}_back.jpg'))
 if i==3: back=ImageOps.mirror(back)
 a,b=palette_pair(fit(front,64),fit(back,64)); folder=OUT/name; folder.mkdir(exist_ok=True); a.save(folder/'front.png'); b.save(folder/'back.png')
 icon=fit(front,32); sheet=Image.new('RGBA',(32,64)); sheet.paste(icon,(0,0)); sheet.paste(icon,(0,32)); sheet.save(folder/'icon_reference.png')
