// Read external i386 COMDAT functions and their real COFF relocations.
const fs=require('fs');
function readObjects(file){
 const b=fs.readFileSync(file),t=b.readUInt32LE(8),n=b.readUInt32LE(12),pool=t+18*n;
 const result=[],syms=[];
 for(let i=0;i<n;){
  const q=t+18*i,off=pool+b.readUInt32LE(q+4);
  const name=b.readUInt32LE(q)?b.toString('ascii',q,q+8).split('\0')[0]:b.toString('ascii',off,b.indexOf(0,off));
  syms[i]={name,sec:b.readInt16LE(q+12),value:b.readUInt32LE(q+8),external:b[q+16]===2};
  i+=1+b[q+17];
 }
 for(const s of syms.filter(x=>x?.external&&x.sec>0)){
  const h=20+(s.sec-1)*40+b.readUInt16LE(16);
  if(!(b.readUInt32LE(h+36)&32))continue;
  const start=b.readUInt32LE(h+20),length=b.readUInt32LE(h+16),fixups=[];
  for(let i=0;i<b.readUInt16LE(h+32);i++){
   const q=b.readUInt32LE(h+24)+10*i,u=syms[b.readUInt32LE(q+4)];
   fixups.push({at:b.readUInt32LE(q),kind:b.readUInt16LE(q+8),name:u.name,local:u.sec===s.sec?u.value:null});
  }
  result.push({symbol:s.name,body:b.toString('base64',start,start+length),fixups});
 }
 return result;
}
module.exports={readObjects};
