// Compile the original vector artwork into native 15-bit GBA screen data.
const fs = require('fs'), {execFileSync: run} = require('child_process');
const out = 'graphics/zap/';
function compile(name, art) {
  const tmp = fs.mkdtempSync('/tmp/zap-'); fs.writeFileSync(tmp+'/a.svg',art); run('inkscape',[tmp+'/a.svg','-o',tmp+'/a.png'],{stdio:'ignore'});
  run('convert',[tmp+'/a.png','-depth','8','rgb:'+tmp+'/a.rgb'],{stdio:'ignore'}); const rgb=fs.readFileSync(tmp+'/a.rgb'); for(const ext of ['png','svg','rgb'])fs.unlinkSync(tmp+'/a.'+ext); fs.rmdirSync(tmp);
  if (rgb.length !== 240*160*3) throw Error(name);
  const bytes = Buffer.alloc(240*160*2);
  for(let i=0;i<240*160;i++) bytes.writeUInt16LE((rgb[3*i]>>3)|((rgb[3*i+1]>>3)<<5)|((rgb[3*i+2]>>3)<<10),2*i);
  fs.writeFileSync(out+name+'.bin',bytes);
}
const scene = (body,bg='#041235') => '<svg xmlns="http://www.w3.org/2000/svg" width="240" height="160" font-family="DejaVu Sans" text-anchor="middle" fill="white"><rect width="240" height="160" fill="'+bg+'"/>'+body+'</svg>';
const label = (x,y,size,s) => '<text x="'+x+'" y="'+y+'" font-size="'+size+'" font-weight="bold">'+s+'</text>';
compile('title',fs.readFileSync(out+'title.svg'));
function hero(x,f){
  const hair=f?'#bfa78b':'#152b61';
  const shadow=f?'#695759':'#091439';
  const light=f?'#f0dec3':'#476ccb';
  let s='<g transform="translate('+x+' 39)"><path fill="#154696" stroke="#52caff" stroke-width="2" d="M-45 0H45V88H-45Z"/>';
  s+='<path stroke="#44cbff" stroke-width="2" fill="none" d="M-44 12L-33 32 -39 31 -21 54 M44 10L32 46 41 37 29 69"/>';
  if(f)s+='<path fill="'+hair+'" stroke="'+shadow+'" d="M10 17Q45 -18 40 39L44 62 26 49 29 70 17 51Z"/>';
  s+='<path fill="'+(f?'#8f213d':'#111e38')+'" d="M-43 87L-39 74 -14 62 14 62 39 74 43 87Z"/><path fill="#fff" d="M-18 65L0 80 18 65 12 88H-12Z"/><path fill="#ffb987" d="M-10 56L-10 69 0 75 10 69 10 56Z"/>';
  s+='<path fill="#ffdbb0" stroke="#2b1322" d="M-24 29Q-25 56 0 65Q25 56 24 29L0 14Z"/>';
  for (let d of [1,-1])s+='<g transform="scale('+d+' 1)"><path fill="white" d="M5 43L19 39Q16 52 6 46Z"/><ellipse cx="11" cy="44" rx="4" ry="5" fill="#19274c"/><circle cx="10" cy="43" r="1.5"/><path stroke="#151634" stroke-width="2" d="M4 43L20 39M5 38L17 34"/></g>';
  s+='<path fill="none" stroke="#873939" d="M-5 55Q1 58 6 54"/>';
  s+='<path fill="'+hair+'" stroke="'+shadow+'" stroke-width="2" d="'+(f?'M-26 60Q-38 4 -4 5Q31 -3 28 54L14 33 8 20 -4 37 -2 23 -20 40Z':'M-26 54L-30 37 -37 39 -29 25 -38 21 -19 15 -23 7 -8 10 -3 2 9 10 24 5 21 14 37 18 29 26 36 36 28 35 25 51 18 30 8 21 -3 40 -1 24 -19 37 -18 28Z')+'"/><path fill="'+light+'" d="M-25 27L-11 13 0 11 -15 21 -10 20Z M10 13L20 17 25 28Z"/></g>';
  return s;
}
compile('choice',scene(label(120,22,14,'Scegli il tuo personaggio')+hero(61,false)+hero(179,true)+label(120,149,10,'A  Conferma       B  Indietro')));
const story=[['Nella regione di Drenastia,','esseri umani e Pokémon','convivono da generazioni.'],['Molti sognano di diventare','grandi allenatori, altri scelgono','una strada diversa.'],['Ma a volte è il destino','a scegliere per noi.'],['E basta un solo incontro','per cambiare ogni cosa...']];
compile('prologue',scene(story.map((page,i)=>page.map((line,j)=>label(120,i*40+10+j*13,10,line)).join('')).join(''),'black'));
