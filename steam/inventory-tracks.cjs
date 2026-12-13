// Usage: node inventory-tracks.cjs <Steam game directory> > tracks.csv
'use strict'
const fs=require('fs'), root=process.argv[2]
if(!root)throw Error('Pass the installed game directory')
process.chdir(root)
const archives={}
function get(f,i){
 const b=archives[f]??=fs.readFileSync(f+'.LS')
 const off=b.indexOf('R'+String(i).padStart(2,'0')+'.DAT')
 if(off<0)throw Error('Missing room '+i)
 const p=b.readUInt32LE(off+13)
 return b.subarray(p+55,p+55+b.readUInt32LE(p+25))
}
// Compare the legacy phase estimate against its accumulated float timestamps.
// Count only backward transitions before the intended rollover.
function drops(count,duration,limit=duration){
 const f=Math.fround, step=f(duration/(1000*count))
 const stamps=[]
 for(let j=0,t=step;j<count;j++,t=f(t+step)) stamps.push(t)
 let prev=0, dropped=0, first=''
 for(let m=0;m<limit;m++){
   const seconds=f(m/1000)
   let index=Math.trunc(seconds/step)
   while(index>0&&stamps[index]<seconds)--index
   if(index<prev){dropped++;first ||= m}
   prev=index
 }
 return [dropped,first]
}
// Steam string resources 5001–5035, indexed by room.
const names="|Tex's office|Carl Linsky's house|Carl Linsky's attic|Carl Linsky's warehouse|Fresno Office|Val Davis' lab|Anasazi landing pad|Anasazi Ruin|Anasazi corridor|Bosworth Clark's lab|Big Surf Lodge|Law and Order lobby|Law and Order men's room|Robert Knott's office|Reception Hall|Robert Knott's cabin|Greg Call's Lab (NEXUS)|Gideon's gallery|Gideon's hallway|Gideon's study|Gideon's game room|Gideon's control room|Gideon's bedroom|San Tomas Mission|Scanner room|John Klaus' lab|Los Gatos Address|Alcatraz cell block A|Alcatraz cell block B|Alcatraz cell block C|Alcatraz cell block D|Alcatraz dungeon|Alcatraz corridor|Robert Knott's cabin|Alcatraz Cells".split('|')
console.log('room,scene,track,local_ids,keys,max_offset,path_length,duration_ms,targets,command_offsets,backsteps_first_half,backsteps_full,first_bad_ms')
// RMAP field order follows 00482cf6 and 0041447f.
function mapping(i){
 const b=get('RMAP',i)
 let p=b.readUInt32LE(4)
 function word(){p+=2;return b.readInt16LE(p-2)}
 function bytes(){while(b.readInt8(p++)!==-1){}}
 for(let j=0;j<2;j++)while(word()!==-1){}
 const script=word()
 word();bytes()
 for(let j=0;j<2;j++)while(word()!==-1)word()
 bytes();bytes()
 const ids=[]
 for(let x;(x=word())!==-1;)ids.push(x)
 return {ids,script}
}
for(const room of fs.readdirSync('DATA').filter(x=>/^R\d+$/i.test(x))){
 const path='DATA/'+room+'/'+room+'.XYZ'
 if(!fs.existsSync(path))continue
 const i=Number(room.slice(1)),{ids,script}=mapping(i),s=get('ROOM',script),b=fs.readFileSync(path)
 const n=b.readUInt32LE(16),p=b.readUInt32LE(20),base=b.readUInt32LE(4)-n
 if(base!==b.readUInt32LE(8)+b.readUInt32LE(12))throw Error(room+' header')
for(let t=0;t<n;t++){
 const k=b.readUInt32LE(p+t*4),end=t+1<n?b.readUInt32LE(p+t*4+4):p,count=(end-k)/32
 if(!Number.isInteger(count)||count<=0||end>b.length)throw Error(room+' invalid key range')
 const local=ids.flatMap((x,l)=>x===base+t?[l]:[])
 const pos=q=>[4,8,12].map(d=>b.readFloatLE(q+d))
 const dist=(a,c)=>Math.hypot(...a.map((x,l)=>x-c[l]))
 let reach=0,travel=0
 for(let q=k+32;q<end;q+=32){
   travel+=dist(pos(q),pos(q-32));reach=Math.max(reach,dist(pos(q),pos(k)))
 }
 // Accept a duration paired with play on the same mapped ID, including
 // groups of duration commands followed by groups of play commands.
 const ops=new Map()
 for(let j=s.readUInt16LE(2);j<s.length-4;j++){
   const id=s.readUInt16LE(j+1)
   if(s[j]!==0x93||!local.includes(id))continue
   const duration=s.readUInt16LE(j+3)*100
   if(!duration)continue
   let a=j+5
   while(s[a]===0x93)a+=5
   for(;s[a]===11&&a+5<=s.length;a+=5){
     if(s.readUInt16LE(a+1)!==id)continue
     if(!ops.has(duration))ops.set(duration,[])
     ops.get(duration).push({target:s.readInt16LE(a+3),offset:j.toString(16)})
     break
   }
 }
 if(!ops.size)ops.set(0,[])
 for(const [duration,commands] of ops){
   const targets=[...new Set(commands.map(x=>x.target))]
   const [total,first]=duration?drops(count,duration):['','']
   const half=duration?Math.ceil(Math.floor(count/2)*duration/count):0
   const early=duration?drops(count,duration,half)[0]:''
   console.log([room,names[i],t,local.join(' '),count,reach.toFixed(3),travel.toFixed(3),
    duration||'',targets.join(' '),commands.map(x=>x.offset).join(' '),early,total,first].join(','))
 }
}
}
