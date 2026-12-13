const fs=require('fs');
const path=require('path');
const output=process.argv[3] || 'build';
fs.mkdirSync(output,{recursive:true});
for(const file of ['MUSIC','MUSICTBL']){
const b=fs.readFileSync(process.argv[2]+'/'+file+'.LS');
for(let i=0;i<b.readUInt32LE(10);i++){
let p=b.readUInt32LE(68+17*i),name=b.toString('ascii',55+i*17,68+i*17).split('\0')[0],n=b.readUInt32LE(p+25),data=b.subarray(p+55,p+55+b.readUInt32LE(p+29));
if(!/^[a-z0-9_ .-]+$/i.test(name)||name==='.'||name==='..')throw Error('Invalid score filename');
if(b[p+24]){
let table=[],out=[],width=9,prev=null;
for(let k=0;k+width<=data.length*8;){
let code=((data[k>>3]|data[(k>>3)+1]<<8|data[(k>>3)+2]<<16)>>(k%8))&((1<<width)-1);k+=width;
if(code===256){table.length=258;width=9;prev=null;continue}
if(code===257)break;
let s=code<256?[code]:code===table.length?[...prev,prev[0]]:table[code];
if(!s)throw Error(name+' '+code+' '+table.length);
out.push(...s);if(prev&&table.length<8192)table.push([...prev,s[0]]);
if(table.length===1<<width&&width<13)width++;
prev=s;
} data=Buffer.from(out);
}
if(data.length!==n)throw Error(name+' '+n+' '+data.length);
fs.writeFileSync(path.join(output,name),data);console.log(name,n);
}}
