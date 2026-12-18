from pathlib import Path
from PIL import Image
import argparse
P=argparse.ArgumentParser(); P.add_argument('source',type=Path); P.add_argument('output',type=Path); a=P.parse_args()
# Coordinates refer to the displayed reference dimensions, not native pixels.
configs={
'Zenri':((1052,1440),['zenri','zentrix','zenithar'],[(120,214),(279,384),(445,556)],[(289,412),(413,523),(540,657),(658,765),(780,867)],[(685,731,737,781),(800,847,852,899),(920,974,978,1036)],(628,680)),
'Evex':((1052,1440),['evex','umbravex','nyxovex'],[(126,222),(292,389),(457,559)],[(310,419),(423,528),(551,659),(664,773),(788,875)],[(658,699,720,761),(785,832,848,895),(914,964,981,1039)],(632,683)),
'Plump':((1536,1024),['plump','dracofay','auraflyre'],[(170,285),(378,506),(603,731)],[(460,623),(625,785)],None,None)}
for sheet,(ref,names,ys,xs,icons,iy) in configs.items():
 im=Image.open(a.source/(sheet+'.png')).convert('RGB'); w,h=im.size
 def save(name,label,box):
  x0,y0,x1,y1=box; crop=im.crop((round(x0*w/ref[0]),round(y0*h/ref[1]),round(x1*w/ref[0]),round(y1*h/ref[1]))); d=a.output/name; d.mkdir(parents=True,exist_ok=True); crop.save(d/(label+'.png'))
 for i,name in enumerate(names):
  y0,y1=ys[i]
  for label,(x0,x1) in zip(['front','back','front_shiny','back_shiny','icon_reference'],xs): save(name,label,(x0,y0,x1,y1))
  if icons:
   x0,x1,x2,x3=icons[i]; save(name,'icon_frame1',(x0,iy[0],x1,iy[1])); save(name,'icon_frame2',(x2,iy[0],x3,iy[1]))
  else:
   x0,x1=[(950,1045),(1140,1285),(1320,1510)][i]; save(name,'shiny_reference',(x0,890,x1,1002))
print('Ritagli di riferimento creati; non sono asset GBA validati.')
