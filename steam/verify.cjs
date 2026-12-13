// Run from steam/. Only --discover reads new symbol placements from the target.
const fs=require('fs'),{image,hex}=require('./image.cjs');
const st=image(process.argv[2]),dvd=image('work/dvd.exe');
if(st.sha!=='5635781f506e953b06df0e28aad2c810bb02d2d64470a158614cbed927e43cfc'||dvd.sha!=='ddcd4a2e907b976a14232f9dd9b63b8ebf5d6a836c8c58dd2d0dfd6c2c2f5d71')throw Error('Wrong image');
const generate=process.argv[3]==='--discover',file='results/placements.json';
const plan=generate?{}:JSON.parse(fs.readFileSync(file));
const objects=require('./work/objects.json'),media=require('./coff.cjs').readObjects('SteamMedia.obj');
const patches=require('./check-bridge.cjs').bridge('SteamBridge.obj');
if(patches.length!==20||objects.length!==3700)throw Error('Incomplete rebuild');
for(let {va,source} of patches)if(!source.equals(st.bytes.subarray(va,va+source.length)))throw Error(hex(va));
const pairs=new Map(fs.readFileSync('results/dvd-to-steam.tsv','utf8').trim().split(/\r?\n/).slice(1).map(line=>{
 let [a,b]=line.split('\t');return [parseInt(a,16),parseInt(b,16)];
}));
function link(o,b,targets,isDVD=false){
 const code=Buffer.from(o.body,'base64'),end=b+code.length;
 const edits=isDVD?[]:patches.filter(p=>p.va<end&&p.va+p.source.length>b);
 if(edits.some(p=>p.va<b||p.va+p.source.length>end))return 'partial';
 for(let f of o.fixups){
  const site=f.at+b;
  if(edits.some(p=>p.va<=site&&p.va+p.source.length>=site+4))continue;
  if(![6,20].includes(f.kind))throw Error('kind '+f.kind);
  const delta=code.readUInt32LE(f.at)-(f.kind===20?site+4:0);
  let sym;
  if(isDVD)sym=f.dvd;
  else if(f.name==='__except_list')sym=0;
  else if(f.local!=null)sym=b+f.local;
  else{
   if(generate)targets[f.at]=(st.u(site)-delta)>>>0;
   sym=targets[f.at];
   if(!Number.isInteger(sym)||sym<st.base||sym>=st.bytes.length)return 'range '+f.at;
   if(f.kind===6&&!st.relocs.has(site))return 'absolute '+f.at;
  }
  code.writeUInt32LE((sym+delta)>>>0,f.at);
 }
 for(let p of edits)p.source.copy(code,p.va-b);
 const target=(isDVD?dvd:st).bytes.subarray(b,end);
 if(!target.equals(code)){
  let i=target.findIndex((v,i)=>code[i]!==v);
  return hex(i)+' '+code.subarray(i,i+8).toString('hex')+' vs '+target.subarray(i,i+8).toString('hex');
 }
 if(!isDVD)place(b,code,o.symbol);
 return {size:code.length,edits:edits.length};
}
const counts={},ranges=[],built=Buffer.alloc(st.bytes.length),coverage=Buffer.alloc(st.bytes.length);
function place(b,code,id){
 if(coverage.subarray(b,b+code.length).some(Boolean))throw Error('Duplicate '+id);
 code.copy(built,b);coverage.fill(1,b,b+code.length);
}
for(let o of objects.sort((a,b)=>a.va-b.va)){
 const key=hex(o.va),b=pairs.get(o.va);
 const check=link(o,o.va,{},true);
 if(!check.size)throw Error(key+' DVD '+check);
 if(!b||(!generate&&!plan[key]))continue;
 const versions={dvd:o};
 if(b>=0x435f80&&b<0x4384bc){
  const m=media.find(x=>x.symbol===o.symbol||x.symbol.split('@@')[0]===o.symbol.split('@@')[0]&&!o.symbol.includes('CacheRectangle'));
  if(m)versions.media=m;
 }
 for(let [name,obj] of Object.entries(versions)){
  if(!generate&&plan[key].name!==name)continue;
  const entry=generate?{b,name,targets:{}}:plan[key];
  const r=link(obj,b,entry.targets);
  if(!r.size){
   if(!generate)throw Error(key+' '+r);
   if(name==='media')console.log(key,obj.symbol,r);
   continue;
  }
  if(generate)plan[key]={...entry,...r};
  else if(entry.size!==r.size||entry.b!==b||entry.edits!==r.edits)throw Error(key);
  ranges.push([b,b+r.size,key]);counts[name]=(counts[name]||0)+1;
  break;
 }
}
for(let [name,b] of [['SeekToByte',0x436f2f],['GetBytePosition',0x43749b]]){
 const obj=media.find(o=>o.symbol.startsWith('?'+name+'@'));
 const entry=generate?{b,name,targets:{}}:plan[name];
 const r=link(obj,b,entry.targets);
 if(!r.size||entry.b!==b||(!generate&&entry.size!==r.size))throw Error(name+' '+r);
 if(generate)plan[name]={...entry,...r};
 ranges.push([b,b+r.size,name]);
}
ranges.sort((a,b)=>a[0]-b[0]);
for(let i=1;i<ranges.length;i++)if(ranges[i][0]<ranges[i-1][1])throw Error('Overlap '+ranges[i]+' '+ranges[i-1]);
if(generate)fs.writeFileSync(file,JSON.stringify(plan,null,1)+'\n');
if(ranges.length!==Object.keys(plan).length)throw Error('Missing object');
console.log(counts,'plus 2 byte-position methods,',3702-ranges.length,'DVD rows without a verified object counterpart');
const {bridge}=require('./check-bridge.cjs');
for(let [name,n] of [['SteamDelta',762],['SteamTables',848]]){
 const blocks=bridge(name+'.obj',n);
 for(let {va,source} of blocks)place(va,source,name);
 console.log(name,n,'blocks,',blocks.reduce((s,o)=>s+o.source.length,0),'bytes');
}
for(let {va,source} of patches){
 if(!coverage[va])place(va,source,'bridge');
 else if(!built.subarray(va,va+source.length).equals(source))throw Error('Overlay '+hex(va));
}
const start=0x401000,end=0x529fc2;
for(let i=start;i<end;i++)if(!coverage[i]||built[i]!==st.bytes[i])throw Error((coverage[i]?'Mismatch ':'Gap ')+hex(i));
console.log('Exact contiguous comparison:',end-start,'bytes (including 113 bytes past VirtualSize)');
if(process.argv[3]==='--runtime'){
 fs.mkdirSync('render/build',{recursive:true});
 fs.writeFileSync('render/build/game.text',built.subarray(start,end));
}
