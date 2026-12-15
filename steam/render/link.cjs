// Link the recovered Steam code and modern x86 runtime into one executable.
'use strict'
const fs = require('node:fs')
const assert = require('node:assert/strict')
const {host,finish}=require('./image.cjs')
const {app,address,symbols}=host()
const exe = fs.readFileSync(process.argv[2])
assert.equal(require('node:crypto').createHash('sha256').update(exe).digest('hex'),
  '5635781f506e953b06df0e28aad2c810bb02d2d64470a158614cbed927e43cfc')
const methods = [
  [0x513d74,'TrackDuration'],[0x513e33,'TrackPlay'],[0x513fdf,'TrackUpdate'],
  [0x500dc0,'RasterCreate'],[0x501055,'RasterDestroy'],[0x502fb4,'DrawRuns'],
  [0x436065,'ClipOpen'],[0x43631e,'ClipReopen'],[0x436485,'ClipClose'],
  [0x43699f,'ClipRun'],[0x436aec,'ClipPause'],[0x436b9b,'ClipRun'],
  [0x436f2f,'ClipPlayAt'],[0x437034,'ClipPlayAt'],[0x437138,'ClipPause'],
  [0x4371e7,'ClipDone'],[0x4372c2,'ClipFrame'],[0x43749b,'ClipTime'],
  [0x4376ce,'ClipRect'],[0x437769,'ClipRect'],[0x4378a3,'ClipVolume'],
  [0x437c31,'ClipWindow'],[0x437fa0,'Noop'],[0x496950,'MediaSetup'],
  [0x4384bc,'Ready'],[0x438580,'PlayerSurface'],[0x438c40,'Noop'],
  [0x438cda,'Noop'],[0x438d7f,'Noop'],[0x438db8,'Noop'],[0x438e9d,'Noop'],
  // The RGB32 FLC constructors share the RGB24 edge routine. Give
  // only their XRGB branch its own RGBA callback below.
  [0x4871bb,'SpriteShadow'],
  [0x40d79a,'AdvancedHelp'],
  [0x4166da,'MoviesHelp'],
  [0x47d158,'BasicHelp'],
  [0x49a8d2,'AudioHelp'],
  [0x47c566,'BasicInit'], [0x47ce51,'BasicDefaults'],
  [0x40c22d,'AdvancedInit'], [0x40ca86,'AdvancedCommand'],
  [0x415fac,'VideoInit'],
  [0x4e6908, 'Video'], [0x4e7c5e,'ReleaseCanvas'],
  [0x4e7988,'BindCanvas'],[0x4e7b99,'BindCanvas'],
  [0x4e7e6d,'Noop'],[0x4e7ee4,'Noop'],[0x4e80a1,'Option'],
  [0x4ad44c,'BeginCanvas'],[0x4ad512,'EndCanvas'],
  [0x462fb0, 'Caps'],
  [0x4e6b1e, 'CanvasActivate'], [0x4e6c09, 'CanvasMode'],
  [0x4e6ce0, 'Mode'],
  [0x4e6e29, 'Primary'],
  [0x4e7088, 'Back'],
  [0x4e83e6, 'Back'],
  [0x4e7f97, 'Flip'],
  [0x50e4b8, 'Camera'],
  [0x5012b1, 'Init'],
  [0x506f90, 'Bits'],
  [0x502f78, 'Option'],
  [0x502708, 'Option'],
  [0x5027cb, 'Option'],
  [0x50283e, 'Filter'],
  [0x502944, 'Begin'],
  [0x5031b7, 'Draw'],
  [0x469796, 'ViewSize'],
  [0x43f525, 'InventoryHit'],
  [0x5038e0, 'Present'],
  [0x503a65, 'Register'],
  [0x505743, 'ClearMaps'],
  [0x502426, 'Noop'],
  [0x50251c, 'Memory'],
  [0x5024f5, 'Memory'],
  [0x505ebc, 'Indices'],
  [0x50608d, 'Refresh'],
  [0x50619f, 'Palette'],
  [0x506316, 'Slot'],
  [0x5063b3, 'Replace'],
  [0x506697, 'Noop'],
  [0x5066f8, 'Budget'],
]
const clientImports = new Map([
  [0x5996d8,'ProfileNumber'], [0x599684,'ProfileString'], [0x5996d4,'ProfileWrite'],
  [0x5997b0,'GetPoint'], [0x599800,'SetPoint'], [0x599768,'Confine']])
const imports = [...new Set(['SoundLevel','MusicLevel','LoadOptions','AudioInit','AudioCommand','VideoCommand','BasicCommand','MenuSession','MenuFinish','AfterWorld','Caption','CaptionMove','LookCenter','TitleBackdrop','Backdrop','Scan','SpriteScan','SpriteEdge','NotebookStill','Painted',...methods.map(m => m[1]), ...clientImports.values()])]
const u32 = p => exe.readUInt32LE(p), put = (p,v) => exe.writeUInt32LE(v,p)
const opt = u32(60)+24, base = u32(opt+28), section = u32(opt+56)
const count = exe.readUInt16LE(opt-18), header = opt+224+40*count
assert(header+40 <= u32(opt+60))
const raw = rva => {
  for(let p=opt+224;p<header;p+=40){
    const delta = rva-u32(p+12)
    if(delta>=0 && delta<u32(p+16)) return delta+u32(p+20)
  }
  throw Error('Unmapped RVA '+rva.toString(16))
}
const code=fs.readFileSync('build/game.text')
assert.equal(code.length,0x129fc2-0x1000)
assert(code.equals(exe.subarray(raw(0x1000),raw(0x1000)+code.length)))
code.copy(exe,raw(0x1000))
require('./menus.cjs')(exe,raw,opt)
const align = (x,n) => Math.ceil(x/n)*n
const data = Buffer.alloc(0x20000)
let used = 0
function reserve(n,alignment=4){
  const offset = align(used,alignment)
  used = offset+n
  assert(used<=data.length)
  return offset
}
const logicalWidth=base+section+reserve(4)
assert.equal(logicalWidth,0x5f4000)
data.writeUInt32LE(800,0)
const relocs=new Set(),targets=new Map()
for(const fn of imports){
 const index=reserve(4)
 data.writeUInt32LE(address(fn),index)
 relocs.add(section+index)
 targets.set(fn,base+section+index)
}
const old=raw(u32(opt+136))
let calls=0
for(let p=old;p<old+u32(opt+140);p+=u32(p+4)){
  const page=u32(p), bytes=u32(p+4)
  assert(bytes>=8 && p+bytes<=old+u32(opt+140))
  for(let i=p+8;i<p+bytes;i+=2){
    const word=exe.readUInt16LE(i)
    if(!(word>>12)) continue
    assert.equal(word>>12,3)
    const rva=page+(word&4095)
    relocs.add(rva)
    if(rva>=0x1000 && rva<0x12a000){
      const a=raw(rva), symbol=clientImports.get(u32(a))
      if(symbol && exe[a-2]===255 && [0x15,0x25].includes(exe[a-1])){
        put(a,targets.get(symbol))
        calls++
      }
    }
  }
}
assert(calls>0)
// Remove superseded bodies and their absolute fixups. Preserve shared
// game entry addresses as small ABI jumps. No old renderer can initialize.
const removed=[]
function erase(first,end,label){
 const p=raw(first-base)
 assert(end>first&&raw(end-base-1)===p+end-first-1)
 for(let i=first-base;i<end-base;i++)relocs.delete(i)
 exe.fill(0,p,p+end-first)
 removed.push({first,end,label})
}
function branch(from,to,op=0xe9){
 const p=raw(from-base)
 exe[p]=op
 exe.writeInt32LE(to-from-5,p+1)
}
function redirect(from,to,label){
 erase(from,to,label)
 branch(from,to)
}
// Archive teardown must accept the same game paths as the resource loader.
for (const [first,end,name] of [[0x49ef6d,0x49f06d,'CloseArchive'],[0x49f06d,0x49f162,'DeleteArchive']]){
 assert.equal(exe.toString('hex',raw(first-base),raw(first-base)+6),'558bec83ec60')
 erase(first,end,name)
 branch(first,address(name))
}
assert.equal(exe.toString('hex',raw(0x461481-base),raw(0x46148a-base)),'8b45f050e8763d0000')
// The native host already checked compatibility before entering the game.
// Skip Sentry's process scan and its legacy screen saver/settings changes.
redirect(0x461481,0x4614a7,'legacy system checker')

// Only the Tex.ini OF_EXIST probe should follow the user profile.
const probe=raw(0x45fb0f-base)
assert.equal(exe.subarray(probe,probe+6).toString("hex"),"ff15a8965900")
relocs.delete(0x45fb11-base)
branch(0x45fb0f,address("SettingsExist"),0xe8)
exe[probe+5]=0x90
// Keep the original handlers callable for Classic and unmodified menu actions.
for(const [slot, expected, name] of [
  [0x52c414,0x45999b,'KeysInit'], [0x52c350,0x459d51,'KeysCommand'],
  [0x52c34c,0x45a9fe,'KeysHelp'], [0x52ad9c,0x41ddbe,'RoomRightDown'],
  [0x52ada0,0x41df88,'RoomRightUp'], [0x52adb4,0x41e084,'RoomPointer']]){
  assert.equal(u32(raw(slot-base)),expected)
  assert(relocs.has(slot-base))
  put(raw(slot-base),address(name))
}
// Leave the profile reader and writer on Classic. Substitute the active
// bindings at gameplay call sites, including the navigation panel.
for(const site of [0x41d655,0x41da2a,0x47dae1,0x47e379,0x47f6e4]){
  const p=raw(site-base)
  assert.equal(exe[p],0xe8)
  assert.equal(site+5+exe.readInt32LE(p+1),0x446526)
  branch(site,address(site===0x41d655?'MotionBindings':'NavBindings'),0xe8)
}

// Add wheel input to the room motion tick without changing key bindings.
assert.equal(exe.toString('hex',raw(0x4f71b7-base),raw(0x4f71bc-base)),'e858140000')
branch(0x4f71b7,address('WheelTick'),0xe8)
// The sweep normalizes its direction. Keep a small guard against zero,
// independent of the player radius and the short-edge rejection test.
// A 0.0052 dead zone discarded slow movement and the second slide pass.
{
  const epsilon = 0.00001
  const guard = raw(0x52f3dc-base), clearance = raw(0x52f3d8-base)
  assert.equal(u32(raw(0x5108dd-base)),0x52f3dc)
  assert.equal(u32(raw(0x510724-base)),0x52f3d8)
  assert.equal(exe.readFloatLE(guard),Math.fround(0.0052))
  assert.equal(exe.readFloatLE(clearance),Math.fround(Math.fround(0.6)+0.004))
  const radius = exe.readFloatLE(raw(0x52f3bc-base))
  assert.equal(radius,Math.fround(0.6))
  exe.writeFloatLE(epsilon,guard)
  // Stop just outside contact. The old 0.004 correction could reverse
  // a short step and produce a repeated bounce against a flat wall.
  exe.writeFloatLE(radius+epsilon,clearance)
  // LimitMotion formerly added 0.004 past an endpoint. Subtract the
  // guard instead. Retain the original absolute-address relocation.
  const endpoint = raw(0x5105ec-base)
  assert.equal(exe.toString('hex',endpoint,endpoint+6),'d805d4f35200')
  assert(relocs.has(0x5105ee-base))
  exe[endpoint+1]=0x25
  put(endpoint+2,0x52f3dc)
}
// SweepTest::Move rejects near-zero steps before the
// normal slide initialization. WalkControl consumes both vectors even
// then. Clear the hidden result and the caller's slide in that branch.
// Both callers pass valid storage, including the second slide pass.
{
  const begin = raw(0x510911-base), end = raw(0x510933-base)
  assert.equal(exe.toString('hex',begin,end),
    '8b4508c700000000008b4508c74004000000008b4508c7400800000000e900000000')
  for (const site of [0x4f8c50,0x4f8d20]) {
    const p = raw(site-base)
    assert.equal(exe[p],0xe8)
    assert.equal(site+5+exe.readInt32LE(p+1),0x51086f)
  }
  const clear = '8910895004895008' // mov [eax+0/4/8],edx
  const code = Buffer.from('31d2' + '8b4508' + clear + '8b4524' + clear,'hex')
  assert(code.length <= end-begin)
  exe.fill(0x90,begin,end)
  code.copy(exe,begin) // existing epilogue reloads the result pointer
}
// Subdivide contact in the first pass only. Keep the native slide pass.
branch(0x4f8c50,address('WalkSweep'),0xe8)
// Keep scene track entry points and retire the accumulating float clock.
erase(0x51384d,0x5138f1,'legacy key retiming')
erase(0x513d74,0x513d9b,'scene duration')
erase(0x513e33,0x514213,'scene play and update')
// Only D3D11 initializes the game raster. WARP is chosen in Gpu::init.
erase(0x4606ea,0x46087f,'renderer selection')
exe.write('c745f002000000',raw(0x4606ea-base),'hex')
branch(0x4606f1,0x46087f)
redirect(0x460916,0x460b89,'software fallback')
redirect(0x461f0a,0x461f69,'software teardown')
erase(0x4fa701,0x500b30,'software raster')
erase(0x500cd0,0x500dc0,'software helpers')
erase(0x500dc0,0x5066c1,'D3D2 raster')
erase(0x50678e,0x506f30,'D3D2 texture conversion')
erase(0x506f90,0x506fd1,'texture format')
erase(0x52f248,0x52f2c0,'software dispatch')
for(const [a,z] of [[0x462fb0,0x4631d5],[0x4e6908,0x4e8321],[0x4e83e6,0x4e863f],[0x4e89f0,0x4e957b],[0x4ad44c,0x4ad590]])
 erase(a,z,'retired display setup')
// Stable linear pixels replace the old surface descriptor and lock protocol.
for(const end of [0x45f168,0x4a2566]){
 assert.equal(exe.toString('hex',raw(end-base-8),raw(end-base)),'8b45088b00ff5058')
 erase(end-8,end,'surface query')
 branch(end-8,address('DescribeCanvas'),0xe8)
 exe.fill(0x90,raw(end-base-3),raw(end-base))
}
redirect(0x4f7618,0x4f76d7,'room overlay surface lock')
redirect(0x460037,0x4600d0,'retrace calibration')
// Keep panel positions, callbacks and 10 ms deadlines. Replace both
// GetTickCount polling loops with a single wait for their existing deadline.
for(const site of [0x404bef,0x40572f,0x477947,0x47ea04,0x4cb22e]){
 assert.equal(u32(raw(site-base)+2),0x5996c4)
 erase(site,site+6,'panel clock')
 branch(site,address('PanelClock'),0xe8)
 exe[raw(site-base+5)]=0x90
}
for(const [site,end,offset] of [[0x405058,0x40506c,0xcc],[0x405751,0x405766,0xa4],[0x47eee9,0x47eefd,0xbc]]){
 assert.equal(u32(raw(site-base)+2),0x5996c4)
 erase(site,end,'panel polling')
 const p=raw(site-base)
 exe.fill(0x90,p,p+end-site)
 exe.set([0xff,0x75,offset],p) // push deadline from the original stack frame
 branch(site+3,address('PanelWait'),0xe8)
 if(site===0x405751)exe.set([0x89,0x45,0xb8],p+8) // next step starts at wake time
}
// SlideWindow counts from the previous wake. PressFrames uses a strict
// greater-than comparison, so the first permitted tick is deadline + 1.
for(const [site,end,offset,add] of [[0x477b43,0x477b60,0xd0,10],[0x4cb246,0x4cb25a,0xf0,1]]){
 const p=raw(site-base)
 assert.equal(u32(p+2),0x5996c4)
 erase(site,end,'animation polling')
 exe.fill(0x90,p,p+end-site)
 exe.set([0x8b,0x45,offset,0x83,0xc0,add,0x50],p)
 branch(site+7,address('PanelWait'),0xe8)
}
// The compositor retains the dragged sprite until the inventory releases
// it. Remove the old save-under allocation, repaint cycle and retrace delay.
redirect(0x43fbc1,0x43fbdd,'inventory background allocation')
erase(0x43fc0d,0x43ff49,'inventory save and restore')
branch(0x43fc0d,address('DragShow'))
branch(0x43fd55,address('DragMove'))
exe[raw(0x43fe7d-base)]=0xc3 // repaint requests no longer hide the item
branch(0x43ff5f,address('DragEnd'),0xe8)
redirect(0x43ffa5,0x43ffcf,'inventory background release')
erase(0x43fff1,0x440177,'inventory room redraw')
exe[raw(0x43fff1-base)]=0xc3
erase(0x42a124,0x42a780,'SoftPEG device configuration and restore')
assert.equal(u32(raw(0x130574)),0x42a5e8)
relocs.delete(0x130574)
put(raw(0x130574),0)
for(const a of [0x42a124,0x42a610])exe[raw(a-base)]=0xc3
erase(0x496950,0x496d82,'legacy movie capability and matte setup')
redirect(0x496ef1,0x496eff,'movie type selection')
erase(0x496f92,0x4971a3,'alternative disc format dispatch')
erase(0x44d6c0,0x44e8eb,'Video for Windows player')
erase(0x49d994,0x49da0c,'AVI imports')
erase(0x46ee70,0x470ce9,'Smacker player')
erase(0x436065,0x439141,'MCI and legacy DVD device management')
erase(0x529f51,0x529f96,'Steam DVD and canvas detours')
for(const site of [0x4bc1b6,0x4bc46f]){
 erase(site,site+5,'old scan publication')
 branch(site,address('FinishCanvasScan'))
}
for(const a of [0x45d25e,0x45d26b]){
 // The old skip branch had equivalent byte and time destinations.
 const p=raw(a-base)
 assert.equal(u32(p),0x32dacc8)
 put(p,0xa618)
}
// Preserve the application-active flag and the original window procedure's
// return path. There is no DirectDraw surface to reacquire after Alt-Tab.
assert.equal(exe.toString('hex',raw(0x2b087),raw(0x2b08c)),'a3fc4e5600')
// SC_TASKLIST and SC_SCREENSAVE are requests, not focus events. Both used
// to clear the active flag and pause WinMan without a matching activation.
// Keep SC_KEYMENU dispatch. All other commands use the existing default arm.
assert.equal(exe.toString('hex',raw(0x2b4ac),raw(0x2b4cb)),
 '817da830f100000f849fffffff817da840f100000f8450ffffffe9c8ffffff')
erase(0x42b416,0x42b493,'synthetic system command focus loss')
erase(0x42b4ac,0x42b4cb,'legacy system command comparisons')
branch(0x42b4ac,0x42b493)
erase(0x42b08c,0x42b0fb,'legacy activation and DirectDraw restoration')
branch(0x42b08c,address('WindowActive'),0xe8)
branch(0x42b091,0x42b0fb)
// Validate the resume probe and the full loads. Listing saves stays header-only.
for (const [target,name,sites] of [
  [0x4917d6,'ReadScene',[0x49115e,0x491572,0x46df66,0x46e272]],
  [0x491a9a,'WriteScene',[0x491a8b,0x448a2b]]
]) {
  for (const site of sites) {
    const p=raw(site-base)
    assert.equal(exe[p],0xe8)
    assert.equal(site+5+exe.readInt32LE(p+1),target)
    branch(site,address(name),0xe8)
  }
}
// If the full read fails after the prompt, take the same path as Cancel.
{
  const p=raw(0x460f31-base)
  assert.equal(exe.subarray(p,p+10).toString('hex'),'e816060300e900000000')
  exe.write('85c0755a90',p+5,'hex')
  assert.equal(0x460f31+9+exe.readInt8(p+8),0x460f94)
}
// Route every streamed narration attachment through the Voice/Movie default.
// Scripted cue gains still replace the default before playback starts.
for (const site of [0x435a7b,0x442a3b,0x44b2ca,0x45080f,0x45236f,0x4525ec,0x483210,0x494835]) {
  const p=raw(site-base)
  assert.equal(exe[p],0xe8)
  assert.equal(site+5+exe.readInt32LE(p+1),0x4f21de)
  branch(site,address('AttachNarration'),0xe8)
}
// The two client events identify reusable PCM slots. Keep the decoder,
// but stream through the last packet and join the worker before teardown.
erase(0x4f3745,0x4f3900,'legacy refill worker')
const workerEntry=raw(0x4f1b29-base)
assert.equal(u32(workerEntry),0x4f3745)
put(workerEntry,address('AudioRefill'))
const closeWorker=raw(0x4f1c5f-base)
assert.equal(exe.subarray(closeWorker,closeWorker+6).toString('hex'),'ff1584955900')
relocs.delete(0x4f1c61-base)
branch(0x4f1c5f,address('JoinAudioRefill'),0xe8)
exe[closeWorker+5]=0x90
for(const [target,name,sites] of [
 [0x4f24af,'StartCue',[0x434893,0x435c48,0x4427bd,0x442c08,0x44b301,0x45089e,0x451c89,0x4523fe,0x45267b,0x453cf4,0x4832ae,0x49488c,0x495ffa]],
 [0x4f258e,'StopCue',[0x407b89,0x41d96b,0x43a90a,0x43b475,0x43c13d,0x43e67f,0x43e9ce,0x43eb5d,0x449202,0x449e15,0x4507a6,0x45224c,0x4524ab,0x45270f,0x480475,0x483368,0x4f2545,0x4f26a9,0x4f2970]],
 [0x4f26ed,'PauseCue',[0x4f28f0]],
 [0x4f27da,'ResumeCue',[0x4f2930]]
]){
 for(const site of sites){
  const p=raw(site-base)
  assert.equal(exe[p],0xe8)
  assert.equal(site+5+exe.readInt32LE(p+1),target)
  branch(site,address(name),0xe8)
 }
}
// Translate the four game-side creations to one-argument constructors.
// A pointer to the output slot is already on the stack before the GUID pushes.
for(const [site,fn] of [[0x4f173a,'CreateMixer'],[0x4f17f2,'CreateListener'],[0x4f2f38,'CreateVoice'],[0x4f2ff3,'CreateVoice']]){
 const p=raw(site-base)
 assert.equal(u32(p+2),0x599884)
 assert(exe[p-15]===0x50&&exe[p-14]===0x68)
 erase(site-14,site+6,'RSX activation')
 branch(site-14,address(fn),0xe8)
 branch(site-9,site+6)
}
for(const a of [0x52f040,0x52f060,0x52f070,0x52f0a0,0x52f0c0,0x52f0d0])erase(a,a+16,'legacy audio identifiers')
// Resolve the score calls into the initialized game data at link time.
const bindings=new Map()
let table=0x5411a0
for(;u32(raw(table-base));table+=36){
 const p=raw(table-base)
 const name=exe.toString('ascii',p+4,exe.indexOf(0,p+4))
 if(symbols.has(name.slice(3))&&name.startsWith('sos'))
    bindings.set(u32(p),name.slice(3))
}
assert.equal(bindings.size,27)
// The original C wrappers adjust argument widths. Retain only the 27
// used by the score controller and resolve their calls statically.
const scoreCalls=[]
let wrapper=0
for(let a=0x49db3a;a<0x49e7df;a++){
 const p=raw(a-base)
 if(exe.toString('hex',p,p+3)==='558bec')wrapper=a
 if(exe.readUInt16LE(p)!==0x15ff)continue
 const name=bindings.get(u32(p+2))
 if(!name)continue
 const end=exe.indexOf(Buffer.from('5f5e5bc9','hex'),p+6)
 assert(wrapper&&end>=0&&end-p<32,name)
 assert([0xc2,0xc3].includes(exe[end+4]))
 scoreCalls.push({first:wrapper,end:a+end-p+(exe[end+4]===0xc2?7:5),name})
 relocs.delete(a+2-base)
 branch(a,address(name),0xe8)
 exe[p+5]=0x90
}
assert.equal(new Set(scoreCalls.map(c=>c.name)).size,bindings.size)
let gap=0x49db3a
for(const call of scoreCalls){
 if(gap<call.first)erase(gap,call.first,'unused sound API')
 gap=call.end
}
if(gap<0x49e7df)erase(gap,0x49e7df,'unused sound API')
erase(0x5411a0,table,'dynamic sound lookup')
erase(0x541fb0,0x541fbc,'SOS library name')
erase(0x49da10,0x49db3a,'score DLL lifecycle')
for(const a of [0x49da10,0x49daf5])exe.write('31c0c3',raw(a-base),'hex')
// Remove stale exception cleanup pointers from the two retired classes.
for(const a of [...relocs]){
 if(a>=section)continue
 const target=u32(raw(a))
 if((a>=0x133680&&a<0x133770&&target>=0x4fa701&&target<0x5066c1)||((a>=0x12ca00&&a<=0x12cacc||a>=0x13159c&&a<=0x131624)&&target>=0x46ee70&&target<0x470ce9)){
  put(raw(a),0);relocs.delete(a)
 }
}
for(const [va,symbol] of methods){
  const rva=va-base, a=raw(rva)
  if(!removed.some(({first,end})=>va>=first&&va<end))assert.equal(exe.toString('hex',a,a+3),'558bec')
  for(let i=-3;i<6;i++) assert(!relocs.has(rva+i))
  exe.writeUInt16LE(0x25ff,a)
  put(a+2,targets.get(symbol))
  relocs.add(rva+2)
}
{
  const rva=0x40c2d0-base,a=raw(rva)
  for(let i=-3;i<6;i++)relocs.delete(rva+i)
  exe.writeUInt16LE(0x25ff,a)
  put(a+2,targets.get('SpriteEdge'))
  relocs.add(rva+2)
}
for(const va of [0x485daa,0x4862de,0x486831]){
  const a=raw(va-base)
  assert.equal(exe.readUInt32LE(a),0x486ece)
  assert(relocs.has(va-base))
  put(a,0x40c2d0)
}
// The default resource archive is GRAPHIC8.LS irrespective of legacy
// VideoMode. Explicit requests for original-only files remain intact.
{
  const p=raw(0x45fd2e-base)
  assert.equal(exe.toString('hex',p,p+6),'0f851c000000')
  exe.fill(0x90,p,p+6)
}
// These are the width terms of (screenWidth - textWidth) / 2.
// MOV EAX,[width] has the same length and register effects as MOV EAX,800.
for(const va of [0x44b6cf,0x45cb6b,0x45cc15,0x45d4c0,0x45d4d8,0x45d4f0,0x45d503,
                 0x45d523,0x45d53e,0x45d577,0x45d58a]){
  const p=raw(va-base)
  assert.equal(exe.toString('hex',p-1,p+4),'b820030000')
  exe[p-1]=0xa1
  put(p,logicalWidth)
  relocs.add(va-base)
}
// These explicit lookups bypass the default archive for inventory glass,
// inventory frame and the interaction FLCs. All are present in GRAPHIC8.
for(const va of [0x53c844,0x53f6e4,0x540344]){
  const p=raw(va-base)
  assert.equal(exe.toString('ascii',p,p+11).toUpperCase(),'GRAPHICS.LS')
  exe.write('GRAPHIC8.LS',p,'ascii')
}
// WinMan owns the real screen width. Use its height to select the original
// art and font profile wherever Steam compared Canvas::width to 640 or 800.
{
  const prefix=Buffer.from('a13ce853008b401c817808','hex')
  let hits=0
  for(let p=exe.indexOf(prefix);p>=0;p=exe.indexOf(prefix,p+1)){
    const at=p+prefix.length, value=u32(at)
    if(value!==640 && value!==800)continue
    exe[at-1]=12
    put(at,value*3/4)
    hits++
  }
  assert.equal(hits,37)
}
// Load, Save, player selection, new player, configuration, hints and help.
// Hook the lifetime of the page, including nested dialogs and cancellation.
for(const site of [0x46d440,0x448115,0x47b8e6,0x42f316,0x444877,0x40d9f4,0x421412]){
  const p=raw(site-base)
  assert.equal(exe[p],0xe8)
  assert.equal(site+5+exe.readInt32LE(p+1),0x4c33d8)
  branch(site,address('FilmMenuModal'),0xe8)
}
for(const [site,target,name] of [[0x4492d4,0x4c33d8,'ExamineModal'],[0x41ec83,0x4a820e,'TitleArt']]){
 const p=raw(site-base)
 assert.equal(exe[p],0xe8)
 assert.equal(site+5+exe.readInt32LE(p+1),target)
 branch(site,address(name),0xe8)
}
// All examination loaders and redraws use the same pair of dialog offsets.
erase(0x449016,0x44905c,'fixed examination origin')
exe.write('89c28b4df0',raw(0x49016),'hex') // EDX = Canvas, ECX = dialog
branch(0x44901b,address('ExamineLayout'),0xe8)
branch(0x449020,0x44905c)
assert.equal(exe.toString('hex',raw(0x46eba),raw(0x46ec0)),'558bec83ec10')
erase(0x446ebf,0x447041,'script event clock')
branch(0x446eba,address('ScriptClock'))
// Keep WinMan's timer slots and cancellation ABI. Deadlines replace the
// old 54 ms callback and floor(request / 55) countdown.
erase(0x4ed8d0,0x4eda08,'window tick divider')
for(const [start,end,name] of [[0x4eda63,0x4edb69,'SetWindowClock'],[0x4edd4d,0x4ede04,'PauseWindowClock']]){
 assert.equal(exe.toString('hex',raw(start-base),raw(start-base)+3),'558bec')
 erase(start+5,end,'window timer arithmetic')
 branch(start,address(name))
}
// Circuit uses the same deciseconds in memory and on disk. No conversion
// on entry/exit, and each later 30-second stage lasts exactly 300 ticks.
for(const [start,expected] of [[0x475591,'c1e0028d04808d0480b93700000099f7f9'],
                               [0x474a9b,'8bc88d04808d04418d0480b96400000099f7f9']]){
 const p=raw(start-base),end=p+expected.length/2
 assert.equal(exe.toString('hex',p,end),expected)
 exe.fill(0x90,p,end)
}
assert.equal(exe.readUInt16LE(raw(0x47556e-base)),0x376a)
exe[raw(0x47556f-base)]=100
assert.equal(u32(raw(0x475ce1-base)),545)
put(raw(0x475ce1-base),300)
// Pace the single outer update shared by room and non-room scripts.
// The last two dispatch sites are private 108 ms and 52 ms animation loops.
for(const [site,old,name] of [[0x462974,0x42ad8f,'GameplayPump'],
                             [0x4c35d0,0x4c6d7e,'DialogDispatch'],[0x4c387f,0x4c6d7e,'DialogDispatch'],
                             [0x439dc4,0x4c6d7e,'DialogDispatch'],[0x4569c0,0x4c6d7e,'DialogDispatch']]){
 const p=raw(site-base)
 assert.equal(exe[p],0xe8)
 assert.equal(site+5+exe.readInt32LE(p+1),old)
 branch(site,address(name),0xe8)
}
for(const [site,iat,name] of [[0x42a93b,0x5996bc,'PanelIdle'],[0x435c63,0x5996c4,'InstructionClock']]){
 const p=raw(site-base)
 assert.equal(exe.readUInt16LE(p),0x15ff)
 assert.equal(u32(p+2),iat)
 assert(relocs.delete(site+2-base))
 branch(site,address(name),0xe8)
 exe[p+5]=0x90
}
// The reset opcode has already computed elapsed milliseconds in EAX.
{
 const site=0x462ec4,p=raw(site-base)
 assert.equal(exe.toString('hex',p,p+10),'e87c7bfcffe9e2ffffff')
 exe[p]=0x50
 branch(site+1,address('ResetPump'),0xe8)
 exe.set([0xeb,0xe4,0x90,0x90],p+6) // resume at 00462eb0
}
// Keep the 32-entry bounds check and script continuation on either
// side of the module call. PuzzleModule pops the three arguments.
{
 const p=raw(0x4141d4-base)
 assert.equal(exe.toString('hex',p,p+16),'8b4510508b450c508b45fcff1083c408')
 exe.set([0xff,0x75,0x10,0xff,0x75,0x0c,0xff,0x75,0xfc],p)
 branch(0x4141dd,address('PuzzleModule'),0xe8)
 exe.fill(0x90,p+14,p+16)
}
// Pass the puzzle's original deadline and MSG to the idle wait. The
// game's message filtering, click cancellation and dispatch stay intact.
{
 const start=0x41f3d9,p=raw(start-base)
 assert.equal(exe.toString('hex',p,p+18),'6a006a006a006a008d45d450ff1594975900')
 assert(relocs.delete(0x41f3e7-base))
 exe.fill(0x90,p,p+18)
 exe.set([0xff,0x75,0xf0,0x8d,0x45,0xd4,0x50],p)
 branch(start+7,address('PuzzleMessage'),0xe8)
 // Observe the actual message removed, preserving the original filter
 // and cancellation logic. Pass the filter mode from the second argument.
 const read=0x41f3f3,q=raw(read-base)
 assert.equal(exe.toString('hex',q,q+16),'6a006a006a008d45d450ff1590975900')
 assert(relocs.delete(0x41f3ff-base))
 exe.fill(0x90,q,q+16)
 exe.set([0xff,0x75,0x0c,0x8d,0x45,0xd4,0x50],q)
 branch(read+7,address('PuzzleRead'),0xe8)
}
// Synchronous puzzle instructions poll the voice and update text every 88 ms.
assert.equal(exe.subarray(raw(0x42c23),raw(0x42c29)).toString('hex'),'ff15c4965900')
assert(relocs.delete(0x442c25-base)) // old absolute GetTickCount import
branch(0x442c23,address('InstructionClock'),0xe8)
exe[raw(0x42c28)]=0x90
// All puzzle clips now use the shared ClipCursor adapter.
assert.equal(exe[raw(0x13a56)],0xe8)
assert.equal(0x413a5b+exe.readInt32LE(raw(0x13a57)),0x4132cc)
branch(0x413a56,address('BrainMove'),0xe8)
// All spoken text goes through the paragraph widget. Avoid saving a
// rectangle from a changing screen or restoring it over another window.
// The offscreen version already has its own image. Draw its shadow and
// glyphs directly on that image, omitting only the opaque backdrop.
assert.equal(exe.toString('hex',raw(0x9ab64),raw(0x9ab6e)),'837d0c000f845d000000')
redirect(0x49ab64,0x49abcb,'voice caption save-under')
assert.equal(0x49b17d+exe.readInt32LE(raw(0x9b179)),0x49b37e)
redirect(0x49b16e,0x49b17d,'offscreen voice caption matte')
// The common reset calls Window::SetText(NULL,0) even for timer expiry.
assert.equal(exe.toString('hex',raw(0x9ac67),raw(0x9ac6d)),'ff90c8000000')
branch(0x49ac67,address('VoiceReset'),0xe8)
exe[raw(0x9ac6c)]=0x90
for (const [site, original, name] of [
  [0x49ba51,0x49ad95,'VoicePaint'],
  [0x49ae86,0x49b37e,'VoiceBackground'], [0x49af9b,0x4a75eb,'VoiceShadow'],
  [0x49b051,0x4a75eb,'VoiceText']
]){
  const p=raw(site-base)
  assert.equal(exe[p],0xe8)
  assert.equal(site+5+exe.readInt32LE(p+1),original)
  branch(site,address(name),0xe8)
}
// Route both MovieSequenceView erase paths and the wrapped text to
// the same layer. Full movie backdrops and list boxes are independent.
for(const site of [0x48e9bd,0x48ea59]){
  const p=raw(site-base)
  assert.equal(exe[p],0xe8)
  assert.equal(site+5+exe.readInt32LE(p+1),0x4a4cfa)
  branch(site,address('SubtitleClear'),0xe8)
}
assert.equal(exe[raw(0x8ec72)],0xe8)
assert.equal(0x48ec77+exe.readInt32LE(raw(0x8ec73)),0x4a75eb)
branch(0x48ec72,address('SubtitleLine'),0xe8)
// Retain elapsed time for skip and end checks. Only the movie pump
// advances subtitles, while the modal dialog owns the sequence.
assert.equal(exe[raw(0x5cf81)],0xe8)
assert.equal(0x45cf86+exe.readInt32LE(raw(0x5cf82)),0x48e66e)
redirect(0x45ce97,0x45cf86,'DVD caption wall clock')
assert.equal(exe[raw(0x5e68a)],0xe8)
assert.equal(0x45e68f+exe.readInt32LE(raw(0x5e68b)),0x4c33d8)
branch(0x45e68a,address('MovieDialog'),0xe8)
// Keep the original scan converter and layout callbacks callable. The former
// Present method is already replaced. Use its dead tail for import thunks.
for(const [va,target,symbol,expected] of [[0x40c2f0,0x4a92cd,'NotebookStill',1],[0x40c2b0,0x4f2b1f,'SoundLevel',2],[0x40c2c0,0x414e2e,'MusicLevel',2],[0x40c2a0,0x46985b,'LoadOptions',3],[0x503950,0x44462f,'MenuSession',1],[0x503960,0x444153,'MenuFinish',18],[0x40c2e0,0x48d1d0,'SpriteScan',26],[0x5038f0,0x48d1d0,'Scan',61],[0x503900,0x49a940,'Caption',2],[0x503910,0x49b8be,'CaptionMove',8],[0x503920,0x4d2973,'LookCenter',1],[0x503930,0x4a4cfa,'Backdrop',5],[0x503940,0x4a4cfa,'TitleBackdrop',1]]){
  let hits=0
  for(let p=raw(0x1000),end=raw(0x12a000);p<end;p++){
    if(exe[p]!==0xe8 || p+0x400c00+5+exe.readInt32LE(p+1)!==target) continue
    const call=p+0x400c00
    if(symbol==='NotebookStill' && call!==0x478796)continue
    if(symbol==='SpriteScan' && (call<0x48866c || call>=0x48d1d0))continue
    if(symbol==='Caption' && call>=0x41d311)continue
    if(symbol==='CaptionMove' && call<0x46b29a)continue
    if(symbol==='TitleBackdrop' && call!==0x41ec1d)continue
    if(symbol==='Backdrop' && ![0x45ca36,0x45da7f,0x45dc5a,0x45e62a,0x45ec93].includes(call))continue
    if(symbol==='LookCenter' && call!==0x41df77)continue
    exe.writeInt32LE(va-(p+0x400c00+5),p+1)
    hits++
  }
  assert.equal(hits,expected)
  const p=raw(va-base)
  for(let i=-3;i<6;i++) relocs.delete(va-base+i)
  exe.writeUInt16LE(0x25ff,p)
  put(p+2,targets.get(symbol))
  relocs.add(va-base+2)
}
// Preserve the original commands for controls that have not changed.
// Use the retired advanced initializer for import thunks.
for(const [slot,target,va,name] of [
 [0x52df04,0x499407,0x40c260,'AudioInit'],[0x52de40,0x499d51,0x40c270,'AudioCommand'],
 [0x52d3b0,0x47c9b4,0x40c280,'BasicCommand'],[0x52a8a8,0x41635b,0x40c290,'VideoCommand']]){
 const p=raw(va-base),v=raw(slot-base)
 assert.equal(u32(v),target)
 assert(relocs.has(slot-base))
 for(let i=-3;i<6;i++)relocs.delete(va-base+i)
 exe.writeUInt16LE(0x25ff,p)
 put(p+2,targets.get(name))
 relocs.add(va-base+2)
 put(v,va)
}
// Notify after the game releases the surface and restore its software cursor.
{
  const rva=0x4c7a62-base,p=raw(rva)
  assert.equal(exe.toString('hex',p,p+10),'e85abf0000e900000000')
  exe.write('ff150000000090909090',p,'hex')
  put(p+2,targets.get('Painted'))
  relocs.add(rva+2)
}
// The room loop draws and advances the software pointer after the raster flip.
{
  const rva=0x4f7ec9-base, p=raw(rva)
  assert.equal(exe.toString('hex',p,p+32),'a13ce853008b88d4000000e8e8bafdffa13ce853008b88d4000000e8bed2fdff')
  for(let i=0;i<32;i++) relocs.delete(rva+i)
  exe.fill(0x90,p,p+32)
  exe.writeUInt16LE(0x15ff,p)
  put(p+2,targets.get('AfterWorld'))
  relocs.add(rva+2)
}
// Both room loaders take animation enabled, regardless of saved preferences.
for(const va of [0x4f4c50,0x4f599c]){
  const p=raw(va-base)
  assert.equal(exe.toString('hex',p,p+6),'8b80a1010000')
  exe.write('b80100000090',p,'hex')
}
for(const a of relocs){
 if(a>=section)continue
 const target=u32(raw(a))
 if(removed.some(({first,end})=>target>=first&&target<end)){
   assert(exe.readUInt16LE(raw(target-base))===0x25ff,'stale reference at '+(a+base).toString(16)+' to '+target.toString(16))
 }
}
const manifest=fs.readFileSync(require('node:path').join(__dirname,'../../distribution/OVERSEER.EXE.manifest'))
finish({app,exe,data,reserve,section,relocs,manifest})
fs.writeFileSync('build/retired.json',JSON.stringify(removed,null,2))
console.log({methods:methods.length,clientCalls:calls,music:bindings.size,retired:removed.reduce((sum,r)=>sum+r.end-r.first,0)})
