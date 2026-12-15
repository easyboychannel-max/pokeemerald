// Original indexed game frames derived from the supplied ZAP design.
const fs=require('fs'), out='graphics/zap/';
const colors=[0,0x080d21,0x242642,0x535676,0xe68c08,0xffd116,0xfff066,0x007ed4,0x22eaff,0xffffff];
function draw(size,back){
 const pix=new Uint8Array(size*size);
 function shape(c,...v){
   for(let y=0;y<size;y++)for(let x=0;x<size;x++){
     let X=(x+.5)*64/size,Y=(y+.5)*64/size,on=false;
     for(let i=0,j=v.length-2;i<v.length;j=i,i+=2)
       if((v[i+1]>Y)!=(v[j+1]>Y)&&X<(v[j]-v[i])*(Y-v[i+1])/(v[j+1]-v[i+1])+v[i])on=!on;
     if(on)pix[y*size+x]=c;
   }
 }
 function side(c,...v){shape(c,...v);shape(c,...v.map((a,i)=>i%2?a:64-a))}
 if(back){
   side(2,32,28,12,39,2,58,8,55,7,64,32,64);
   side(5,32,29,16,30,3,44,12,43,4,52,15,49,10,57,25,48,20,60,32,55);
   side(6,17,32,7,43,17,39,14,44,26,34);
   shape(7,22,44,42,44,32,62);shape(8,24,44,40,44,32,56);
 }else{
   side(2,31,34,19,40,16,54,10,60,22,60,32,45);
   side(5,31,36,19,36,13,48,17,47,13,54,24,49,23,53,31,44);
   side(9,13,57,10,61,15,60,17,57,16,61,20,60,21,56);
   side(2,29,22,14,23,5,31,2,46,6,43,9,47,15,41,20,32,31,39);
   side(5,23,23,10,25,5,32,14,29,9,34,20,31,18,36,27,30);
   side(3,14,33,6,35,3,43,8,38,7,44,11,40);
   shape(8,25,28,39,28,32,41);
 }
 const sy=back?1.55:1, ox=back?-.55*32:0;
 function head(c,...v){side(c,...v.map((a,i)=>a*sy+(i%2?0:ox)))}
 head(2,32,11,26,10,16,1,18,15,10,12,18,22,12,21,24,29,32,31);
 head(5,32,6,29,10,17,2,21,15,12,12,21,19,16,19,25,24,23,18,32,26);
 head(6,32,7,28,12,21,7,27,15,32,19);
 head(1,18,6,19,14,24,16);
 if(!back){
   head(2,32,22,21,16,24,22,19,21,28,28,32,29);
   head(9,23,18,30,23,26,23);
   head(8,24,19,28,21,28,23,26,22);
   shape(8,29,13,35,13,32,22);shape(9,30,25,34,25,32,26);
 }else head(2,32,22,21,18,25,25,20,24,32,32);
 const result=pix.slice();
 for(let i=0;i<pix.length;i++) if(!pix[i]&&[i-1,i+1,i-size,i+size].some(k=>pix[k]))result[i]=1;
 return result;
}
function tiles(size,back,map){
 const data=draw(size,back),bytes=[];
 for(let y=0;y<size;y+=8)for(let x=0;x<size;x+=8)
 for(let r=0;r<8;r++)for(let t=0;t<8;t+=2){
    let i=(r+y)*size+x+t;
    bytes.push(map[data[i]]|(map[data[i+1]]<<4));
 }
 return Buffer.from(bytes);
}
const direct=colors.map((c,i)=>i),pal=Buffer.alloc(32);
colors.forEach((v,i)=>pal.writeUInt16LE(((v>>19)&31)|((v>>6)&992)|((v&248)<<7),i*2));
function save(name,bytes){
 const b=Buffer.alloc(4+bytes.length*9/8);
 b.writeUInt32LE(16+bytes.length*256);
 for(let i=0;i<bytes.length;i+=8)bytes.copy(b,5+i*9/8,i,i+8);
 fs.writeFileSync(out+name+'.bin',b);
}
const front=tiles(64,false,direct);
save('front',Buffer.concat([front,front]));save('back',tiles(64,true,direct));save('colors',pal);
fs.writeFileSync(out+'walk.bin',tiles(16,false,direct));
fs.writeFileSync(out+'fieldpal.bin',pal);
const icon=tiles(32,false,[0,15,14,1,4,5,3,9,12,3]);
fs.writeFileSync(out+'icon.bin',Buffer.concat([icon,icon]));
