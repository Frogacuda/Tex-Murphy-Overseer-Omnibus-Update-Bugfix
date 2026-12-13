const fs=require('fs'),{image,hex}=require('./image.cjs');
function bridge(file,countExpected=20){
const obj=fs.readFileSync(file);
const table=obj.readUInt32LE(8),count=obj.readUInt32LE(12),strings=table+count*18;
const markers=[];
if(obj.readUInt16LE(0)!==0x14c||obj.readUInt16LE(52)!==0)throw Error('Expected i386 COFF with fixed, fully resolved fragments');
for(let i=0;i<count;){
 let q=table+18*i,off=strings+obj.readUInt32LE(q+4);
 let name=obj.readUInt32LE(q)?obj.toString('ascii',q,q+8).split('\0')[0]:obj.toString('ascii',off,obj.indexOf(0,off));
 if(obj.readUInt16LE(q+12)===1&&(/^VA[0-9A-F]{8}$/.test(name)||name==='EndFragments'))markers.push([obj.readUInt32LE(q+8),name]);
 i+=1+obj[q+17];
}
markers.sort((a,b)=>a[0]-b[0]);
if(markers.length!==countExpected+1||markers[0][0]!==0||markers.at(-1)[1]!=='EndFragments'||markers.at(-1)[0]!==obj.readUInt32LE(36))throw Error('Missing fragment or section boundary '+markers.length);
const parts=[];
for(let i=0;i<markers.length-1;i++){
 const [off,name]=markers[i],n=markers[i+1][0]-off,va=parseInt(name.slice(2),16);
 const start=obj.readUInt32LE(40)+off,source=obj.subarray(start,start+n);parts.push({va,source});
}
return parts;
}
module.exports={bridge};
if(require.main===module){
const p=image(process.argv[2]),parts=bridge(process.argv[3]);
for(const {va,source} of parts){
 const n=source.length,name=hex(va),target=p.bytes.subarray(va,va+n);
 if(!source.equals(target)||n<=0){console.error(name,source.toString('hex'),target.toString('hex'));process.exitCode=1;}
 else console.log(hex(va),n,'exact');
}
if(!process.exitCode)console.log(parts.length,'fragments,',parts.reduce((n,s)=>n+s.source.length,0),'bytes including padding');
}
