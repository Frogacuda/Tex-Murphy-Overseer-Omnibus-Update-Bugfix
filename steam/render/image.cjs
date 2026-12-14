// Compose the recovered engine and the MSVC application at link time.
// reserve.asm keeps all compiler-generated RVAs stable, including TLS,
// security cookies, CRT initializers and exception records.
'use strict'
const fs=require('node:fs'),assert=require('node:assert/strict')
const align=(v,n)=>Math.ceil(v/n)*n
function image(bytes){
 const r=p=>bytes.readUInt32LE(p),opt=r(60)+24
 assert.equal(bytes.readUInt16LE(opt),267)
 assert.equal(r(opt+28),0x400000)
 const sections=[]
 for(let i=0;i<bytes.readUInt16LE(opt-18);i++){
  const p=opt+224+i*40
  sections.push({name:bytes.toString('ascii',p,p+8).split('\0')[0],va:r(p+12),length:r(p+8),flags:r(p+36),body:bytes.subarray(r(p+20),r(p+20)+r(p+16))})
 }
 const raw=v=>{
  const i=sections.findIndex(s=>v>=s.va&&v-s.va<s.body.length)
  assert(i>=0,'unmapped '+v.toString(16))
  return r(opt+224+i*40+20)+v-sections[i].va
 }
 const string=p=>bytes.toString('ascii',p,bytes.indexOf(0,p))
 return {r,opt,sections,raw,bytes,string}
}
function host(){
 const app=image(fs.readFileSync('build/host.exe'))
 const symbols=new Map()
 for(const line of fs.readFileSync('build/host.map','utf8').split(/\r?\n/)){
  const m=line.match(/^\s+0001:[\da-f]+\s+[_@](\w+)(?:@\d+)?\s+([\da-f]+)\s+(?:f\s+)?(\w+\.obj)\s*$/i)
  if(!m||!['reserve.obj','game.obj','adapter.obj','music.obj'].includes(m[3]))continue
  symbols.set(m[1],parseInt(m[2],16))
 }
 assert.equal(symbols.get('gameSpace'),0x401000)
 const address=name=>{
  const a=symbols.get(name)
  assert(a>=0x601000,'missing host symbol '+name)
  return a
 }
 return {app,address,symbols}
}
// Reserve one more root entry in the fixed Steam resource tree. Updating
// the finished PE with mt.exe can move the runtime into the reserved gap.
function embedManifest(s,xml){
 const old=s.body
 const count=old.readUInt16LE(12)+old.readUInt16LE(14)
 const slot=16+count*8
 assert.equal(old.readUInt32LE(slot-8),14) // last type is RT_GROUP_ICON
 const type=old.length+8, name=type+24, entry=name+24, payload=entry+16
 const b=Buffer.alloc(payload+xml.length)
 assert(align(b.length,512)<=s.length,'resource section overflow')
 old.copy(b,0,0,slot)
 old.copy(b,slot+8,slot)
 // Both directory offsets and name string offsets are relative to the
 // resource root. Leaf data addresses are absolute RVAs.
 const visited=new Set()
 function shift(dir,depth){
  if(visited.has(dir))return
  visited.add(dir)
  const n=b.readUInt16LE(dir+12)+b.readUInt16LE(dir+14)
  for(let i=0;i<n;i++){
   const p=dir+16+8*i,key=b.readUInt32LE(p),child=b.readUInt32LE(p+4)
   if(key>=0x80000000)b.writeUInt32LE(key+8,p)
   b.writeUInt32LE(child+8,p+4)
   const next=(child&0x7fffffff)+8
   if(child>=0x80000000)shift(next,depth+1)
   else{
    assert.equal(depth,2)
    b.writeUInt32LE(b.readUInt32LE(next)+8,next)
   }
  }
 }
 shift(0,0)
 b.writeUInt16LE(old.readUInt16LE(14)+1,14)
 b.writeUInt32LE(24,slot) // RT_MANIFEST
 b.writeUInt32LE(0x80000000+type,slot+4)
 b.writeUInt16LE(1,type+14)
 b.writeUInt32LE(1,type+16) // CREATEPROCESS_MANIFEST_RESOURCE_ID
 b.writeUInt32LE(0x80000000+name,type+20)
 b.writeUInt16LE(1,name+14) // neutral language, ID zero
 b.writeUInt32LE(entry,name+20)
 b.writeUInt32LE(s.va+payload,entry)
 b.writeUInt32LE(xml.length,entry+4)
 xml.copy(b,payload)
 s.body=b
}
function finish({app,exe,data,reserve,section,relocs,manifest}){
 const legacy=image(exe)
 const {bytes,r,opt,raw}=app
 const sections=legacy.sections.slice(0,5)
 assert.deepEqual(sections.map(s=>s.name),['.text','.rdata','.data','.idata','.rsrc'])
 sections[0].length=sections[0].body.length
 // PE section RVAs must be consecutive at page granularity. Reuse the
 // retired relocation and import pages as zero-filled virtual padding.
 sections[4].length=section-sections[4].va
 assert.equal(legacy.r(legacy.opt+112),sections[4].va)
 embedManifest(sections[4],manifest)
 const dirs=[]
 for(const file of [legacy,app]){
  const {bytes,r,opt,raw,string}=file
  for(let p=raw(r(opt+104));r(p+12);p+=20){
   const dll=string(raw(r(p+12)))
   if(file===legacy&&/^TexDll\./i.test(dll))continue
   if(file===legacy&&/^(DDRAW|smackw32|AVIFIL32|MSVFW32)\./i.test(dll)){
    for(let q=raw(r(p)),iat=raw(r(p+16));r(q);q+=4,iat+=4){
     const hint=raw(r(q))
     bytes.fill(0,hint,hint+2+string(hint+2).length)
     bytes.writeUInt32LE(0,q);bytes.writeUInt32LE(0,iat)
    }
    bytes.fill(0,raw(r(p+12)),raw(r(p+12))+dll.length)
    continue
   }
   if(file===app||!(/^(WINMM|ole32)\./i.test(dll))){
    dirs.push(bytes.subarray(p,p+20));continue
   }
   // Split the old IAT around retired device commands without moving live slots.
   let group=[]
   function flush(){
    if(!group.length)return
    const start=reserve(4*(group.length+1)),desc=Buffer.alloc(20)
    desc.writeUInt32LE(section+start,0)
    desc.writeUInt32LE(r(p+12),12)
    desc.writeUInt32LE(group[0].iat,16)
    group.forEach(({hint},i)=>data.writeUInt32LE(hint,start+4*i))
    dirs.push(desc);group=[]
   }
   for(let i=0,q=raw(r(p));r(q+i);i+=4){
    const hint=r(q+i),iat=r(p+16)+i,name=string(raw(hint)+2)
    if(['CoCreateInstance','mciSendCommandA','mciGetErrorStringA'].includes(name)){
     flush()
     bytes.fill(0,raw(hint),raw(hint)+2+name.length)
     bytes.writeUInt32LE(0,raw(iat))
    }else group.push({hint,iat})
   }
   flush()
  }
 }
 const imports=Buffer.concat([...dirs,Buffer.alloc(20)])
 const directory=reserve(imports.length)
 imports.copy(data,directory)
 const used=reserve(0)
 assert(section+used<=0x201000)
 sections.push({name:'.ovdata',va:section,length:0x201000-section,body:data.subarray(0,used),flags:0xc0000040})
 const [text,...other]=app.sections
 assert.equal(text.va,0x1000)
 assert(text.body.subarray(0,0x200000).every(v=>!v))
 sections.push({...text,name:'.runtime',va:0x201000,length:text.length-0x200000,body:text.body.subarray(0x200000)})
 const old=other.pop()
 assert.equal(old.name,'.reloc')
 sections.push(...other)
 for(let p=raw(r(opt+136)),end=p+r(opt+140);p<end;p+=r(p+4)){
  const len=r(p+4)
  assert(len>=8&&p+len<=end)
  for(let q=p+8;q<p+len;q+=2){
   const w=bytes.readUInt16LE(q)
   if(!w)continue
   assert.equal(w>>12,3)
   const at=r(p)+(w&4095)
   assert(at>=0x201000)
   relocs.add(at)
  }
 }
 const reloc=Buffer.alloc(relocs.size*12)
 let page=-1,start=0,n=0
 for(const a of [...relocs].sort((a,b)=>a-b)){
  if(page!==(a&~4095)){
   page=a&~4095;start=align(n,4);n=start+8;reloc.writeUInt32LE(page,start)
  }
  reloc.writeUInt16LE(0x3000+(a-page),n);n+=2
  reloc.writeUInt32LE(align(n-start,4),start+4)
 }
 n=align(n,4)
 sections.push({...old,length:n,body:reloc.subarray(0,n)})
 const header=Buffer.alloc(align(opt+224+sections.length*40,512))
 bytes.copy(header,0,0,opt+224)
 const set=(p,v)=>header.writeUInt32LE(v,opt+p)
 header.writeUInt16LE(sections.length,opt-18)
 set(16,r(opt+16));set(20,0x1000);set(24,0x12a000)
 set(56,align(old.va+n,4096));set(60,header.length);set(64,0)
 for(const i of [0,2]){
  set(96+i*8,legacy.r(legacy.opt+96+i*8))
  set(100+i*8,legacy.r(legacy.opt+100+i*8))
 }
 set(116,sections[4].body.length)
 set(104,section+directory);set(108,imports.length)
 set(136,old.va);set(140,n)
 set(144,0);set(148,0)
 // Preserve the MSVC IAT directory for loader protection on read-only .rdata.
 let offset=header.length,code=0,initialized=0,bss=0,end=0
 const out=[header]
 for(const [i,s] of sections.entries()){
  assert(s.va===(end||0x1000),s.name);end=align(s.va+s.length,4096)
  const p=224+i*40,len=align(s.body.length,512)
  header.write(s.name,opt+p,8,'ascii')
  set(p+8,s.length);set(p+12,s.va);set(p+16,len);set(p+20,offset);set(p+36,s.flags)
  out.push(s.body,Buffer.alloc(len-s.body.length));offset+=len
  if(s.flags&32)code+=len
  else initialized+=len
  bss+=Math.max(0,s.length-len)
 }
 set(4,code);set(8,initialized);set(12,bss)
 const result=Buffer.concat(out)
 const check=image(result)
 assert.equal(check.r(check.opt+16),r(opt+16))
 fs.writeFileSync('build/Overseer.Current.exe',result)
}
module.exports={host,finish,image}
