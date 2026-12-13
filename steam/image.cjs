const fs=require('fs'), crypto=require('crypto');
const hex=n=>n.toString(16).padStart(8,'0');
function image(path){
 const raw=fs.readFileSync(path),pe=raw.readUInt32LE(60),opt=pe+24,base=raw.readUInt32LE(opt+28);
 const bytes=Buffer.alloc(base+raw.readUInt32LE(opt+56)),sections=[];
 for(let i=0;i<raw.readUInt16LE(pe+6);i++){
  const q=opt+raw.readUInt16LE(pe+20)+40*i,start=base+raw.readUInt32LE(q+12),off=raw.readUInt32LE(q+20);
  raw.copy(bytes,start,off,off+raw.readUInt32LE(q+16));
  sections.push({name:raw.toString('ascii',q,q+8).split('\0')[0],start,end:start+raw.readUInt32LE(q+8)});
 }
 const u=a=>bytes.readUInt32LE(a),str=a=>bytes.toString('latin1',a,bytes.indexOf(0,a)),dir=i=>base+raw.readUInt32LE(opt+96+i*8);
 const imports=new Map(),exports=new Map(),relocs=new Set();
 for(let d=dir(1);u(d+12);d+=20){
  let dll=str(base+u(d+12));
  for(let p=base+(u(d)||u(d+16)),a=base+u(d+16);u(p);p+=4,a+=4){
   let sym=u(p);imports.set(a,dll+'!'+(sym>>>31?'#'+(sym&65535):str(base+sym+2)));
  }
 }
 let d=dir(0);
 for(let i=0;i<u(d+24);i++)exports.set(str(base+u(base+u(d+32)+i*4)),base+u(base+u(d+28)+4*bytes.readUInt16LE(base+u(d+36)+i*2)));
 for(let p=dir(5),end=p+raw.readUInt32LE(opt+140);p<end&&u(p+4)>=8;p+=u(p+4)){
  for(let j=8;j<u(p+4);j+=2){let v=bytes.readUInt16LE(p+j);if(v>>>12===3)relocs.add(base+u(p)+(v&4095));}
 }
 return {bytes,sections,imports,exports,relocs,u,str,base,sha:crypto.createHash('sha256').update(raw).digest('hex')};
}
module.exports={image,hex};
