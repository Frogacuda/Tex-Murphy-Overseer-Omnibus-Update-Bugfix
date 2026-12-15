'use strict'
const fs=require('node:fs'),assert=require('node:assert/strict')
const {r,opt,sections,raw,bytes,string}=require('./image.cjs').image(
 fs.readFileSync(process.argv[2] || 'build/Overseer.Current.exe'))
assert(r(opt+16)>=0x201000)
assert.equal(bytes.readUInt16LE(opt+70)&0x140,0x140)
// Movement and edge clearance should not share the short-edge threshold.
assert.equal(bytes.readFloatLE(raw(0x12f3dc)),Math.fround(0.00001))
assert.equal(bytes.readFloatLE(raw(0x12f3d8)),Math.fround(Math.fround(.6)+.00001))
assert.equal(bytes.toString('hex',raw(0x1105ec),raw(0x1105f2)),'d825dcf35200')
assert.equal(bytes[raw(0xf8c50)],0xe8)
const walkTarget=0xf8c55+bytes.readInt32LE(raw(0xf8c51))
assert(walkTarget>=0x201000 && sections.some(s=>s.flags&0x20000000 && walkTarget>=s.va && walkTarget<s.va+s.length))
assert.equal(0xf8d25+bytes.readInt32LE(raw(0xf8d21)),0x11086f)
// Both caption targets must bypass the legacy matte and save-under.
for(const [from,to] of [[0x9ab64,0x9abcb],[0x9b16e,0x9b17d]]){
  assert.equal(bytes[raw(from)],0xe9)
  assert.equal(from+5+bytes.readInt32LE(raw(from+1)),to)
}
for(const site of [0x9ac67,0x9ba51,0x9ae86,0x9af9b,0x9b051]){
  assert.equal(bytes[raw(site)],0xe8)
  const dest=site+5+bytes.readInt32LE(raw(site)+1)
  assert(sections.some(s=>s.name==='.runtime' && dest>=s.va && dest<s.va+s.length))
}
// Require a process manifest in the final image, including renamed builds.
function resourceChild(dir,id,branch){
 const n=bytes.readUInt16LE(dir+12)+bytes.readUInt16LE(dir+14)
 for(let i=0;i<n;i++){
  const p=dir+16+i*8
  if(r(p)!==id)continue
  const child=r(p+4)
  assert.equal(child>=0x80000000,branch)
  return root+(child&0x7fffffff)
 }
 assert.fail('missing resource ID '+id)
}
const root=raw(r(opt+112))
const manifestEntry=resourceChild(resourceChild(resourceChild(root,24,true),1,true),0,false)
const xml=raw(r(manifestEntry))
const manifest=bytes.toString('utf8',xml,xml+r(manifestEntry+4))
assert(manifest.includes('requestedExecutionLevel level="asInvoker"'))
assert(/<dpiAware[^>]*>true<\/dpiAware>/.test(manifest))
// The only special WM_SYSCOMMAND case left is SC_KEYMENU. All other
// requests must reach default processing without mutating focus.
assert.equal(bytes.toString('hex',raw(0x2b49f),raw(0x2b4ac)),'817da800f100000f8441ffffff')
assert.equal(bytes[raw(0x2b4ac)],0xe9)
assert.equal(0x2b4b1+bytes.readInt32LE(raw(0x2b4ad)),0x2b493)
assert(bytes.subarray(raw(0x2b416),raw(0x2b493)).every(b=>b===0))
let end=0
for(const s of sections){
 assert(s.va>=end,s.name)
 assert(!(s.flags&0x80000000 && s.flags&0x20000000),s.name)
 end=s.va+s.length
}
const required=new Set('kernel32 user32 gdi32 advapi32 winmm ole32 d3d11'.split(' ').map(n=>n+'.dll'))
const seen=new Set()
for(let p=raw(r(opt+104));r(p+12);p+=20){
 const dll=string(raw(r(p+12))).toLowerCase()
 assert(required.has(dll),dll)
 seen.add(dll)
 for(let q=raw(r(p));r(q);q+=4){
  if(r(q)>=0x80000000)continue
  const name=string(raw(r(q))+2)
  assert(!/^mci/i.test(name),name)
  if(r(p+16)<0x200000)assert.notEqual(name,'CoCreateInstance')
 }
}
assert.deepEqual(seen,required)
for(let v=0x12f248;v<0x12f2c0;v+=4)assert.equal(r(raw(v)),0)
for(let v=0x12f2c0;v<0x12f338;v+=4)assert(r(raw(v))>=0x401000,v.toString(16))
for(const v of [0x4ad44c,0x4ad512,0x4e7c5e,0x5012b1,0x502fb4,0x5031b7,0x5038e0,0x436065,0x4371e7,0x496950,0x513d74,0x513e33,0x513fdf]){
 const p=raw(v-0x400000)
 assert.equal(bytes.readUInt16LE(p),0x25ff,v.toString(16))
 const target=r(raw(r(p+2)-0x400000))
 assert(target>=0x601000 && sections.some(s=>s.flags&0x20000000 && target-0x400000>=s.va && target-0x400000<s.va+s.length))
}
console.log('Integrated entry points, imports and memory protections checked.',[...seen].join(' '))
