// Original indexed game frames derived from the supplied ZAP design.
const fs=require('fs'), out='graphics/zap/';
const colors=[0,0x080d21,0x242642,0x535676,0xe68c08,0xffd116,0xfff066,0x007ed4,0x22eaff,0xffffff,0x484957,0x747581,0xc63855];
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
 // Profilo in lotta adattato dalla tavola di Lenny Oliveira.
 if(back){
   // Dorso, spalla e ciuffi della coda
   shape(4,2,63,4,54,10,57,3,44,1,37,18,42,18,23,26,31,34,52,30,64);
   shape(5,3,39,13,43,12,39,18,42,17,32,19,24,29,39,14,54,8,50);
   shape(6,2,38,12,42,16,47,10,45);
   shape(6,3,63,4,55,12,63,12,58,18,64);
   shape(2,12,59,25,43,34,32,46,37,40,47,48,64,26,64,25,56,17,64);
   shape(10,13,59,26,44,31,49,26,51,16,63);
   shape(11,14,58,26,44,27,48);
   shape(10,30,52,43,58,47,64,31,64);
   // Criniera
   shape(1,21,24,36,32,41,49,45,46,48,49,51,49,43,63,36,60);
   shape(4,22,25,35,32,40,50,43,45,46,49,46,46,51,50,43,62,36,59);
   shape(6,23,26,34,32,38,39,38,47,41,45,40,52,44,48,44,52,49,50,43,59,35,54,29,43,33,46);
   shape(7,37,51,41,57,42,55,42,60,46,57,40,64,37,59);
   shape(8,38,52,41,58,42,56,42,61,45,58,41,63);
   // Muso, orecchio e cresta
   shape(2,26,17,42,10,54,18,58,27,57,32,60,34,58,38,54,40,40,40,36,35);
   shape(10,35,23,53,21,57,29,56,32,59,34,57,37,54,39,46,38,41,35);
   shape(1,51,34,56,35,57,34,56,36);
   shape(9,52,34,54,34,53,35);
   shape(1,49,20,55,27,54,31,50,28);
   shape(9,50,23,54,28,51,28);
   shape(8,53,26,54,30,52,28);
   shape(7,52,8,57,13,61,21,60,25,57,28,54,21);
   shape(8,53,10,58,16,59,24,56,20);
   shape(4,30,5,45,10,43,5,51,11,56,21,55,27,49,20,48,28,43,31,45,36,34,35,24,24,26,25,21,18,25,20,20,13,26,10);
   shape(6,21,13,26,11,34,15,29,4,46,12,44,6,51,13,55,22,54,25,49,19,48,26,41,29,45,33,35,34,29,28,37,31,26,25,23,20,28,22);
   shape(1,30,5,39,10,47,22,37,19,29,20);
   shape(10,31,6,40,12,43,17,31,18);
   shape(12,33,12,37,17,35,17);
   shape(5,30,5,38,7,46,14,49,20,42,13);
   shape(6,36,17,42,17,47,23,39,20);
   shape(7,31,19,40,21,49,28,44,26,45,29);
   shape(8,33,20,39,21,45,26,41,25);
   shape(1,30,24,42,30,36,29);
 }else{
   side(2,31,34,19,40,16,54,10,60,22,60,32,45);
   side(5,31,36,19,36,13,48,17,47,13,54,24,49,23,53,31,44);
   side(9,13,57,10,61,15,60,17,57,16,61,20,60,21,56);
   side(2,29,22,14,23,5,31,2,46,6,43,9,47,15,41,20,32,31,39);
   side(5,23,23,10,25,5,32,14,29,9,34,20,31,18,36,27,30);
   side(3,14,33,6,35,3,43,8,38,7,44,11,40);
   shape(8,25,28,39,28,32,41);
 const head=side;
 head(2,32,11,26,10,16,1,18,15,10,12,18,22,12,21,24,29,32,31);
 head(5,32,6,29,10,17,2,21,15,12,12,21,19,16,19,25,24,23,18,32,26);
 head(6,32,7,28,12,21,7,27,15,32,19);
 head(1,18,6,19,14,24,16);
   head(2,32,22,21,16,24,22,19,21,28,28,32,29);
   head(9,23,18,30,23,26,23);
   head(8,24,19,28,21,28,23,26,22);
   shape(8,29,13,35,13,32,22);shape(9,30,25,34,25,32,26);
 }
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
