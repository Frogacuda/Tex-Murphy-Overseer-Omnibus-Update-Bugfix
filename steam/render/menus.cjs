'use strict'
// Only called after link.cjs validates the original Steam image. Keep all
// templates in their original resource slots. Reuse the control records,
// including their game-specific class/style, tab stops and font metadata.
const assert = require('node:assert/strict')
module.exports = function menus(b,raw,opt) {
  const u16=p=>b.readUInt16LE(p), u32=p=>b.readUInt32LE(p)
  const root=raw(u32(opt+112))
  function entries(p){
    return new Map(Array.from({length:u16(p+12)+u16(p+14)},(_,i)=>
      [u32(p+16+i*8),root+(u32(p+20+i*8)&0x7fffffff)]))
  }
  const directory=entries(entries(root).get(5))
  function read(id){
    const langs=entries(directory.get(id))
    assert.equal(langs.size,1)
    const entry=[...langs.values()][0], start=raw(u32(entry)), size=u32(entry+4)
    let q=start+18
    function word(){ q+=2; return u16(q-2) }
    function string(){
      let value='', c
      while((c=word())){
        if(c===65535)return word()
        value+=String.fromCharCode(c)
      }
      return value
    }
    string();string();string()
    if(u32(start)&64){word();string()}
    const head=b.subarray(start,q), items=[]
    for(let i=0;i<u16(start+8);i++){
      const a=(q+3)&~3
      q=a+16
      const cid=word(), type=string(), prefix=Buffer.from(b.subarray(a,q)), text=string()
      assert.equal(word(),0)
      items.push({cid,type,prefix,text})
    }
    assert(q<=start+size)
    return {entry,start,size,head,items}
  }
  function update(id,make){
    const {entry,start,size,head,items}=read(id)
    const item=(cid,text)=> {
      const source=items.find(x=>x.cid===cid)
      assert(source,'Missing control '+cid)
      return {...source,text:text??source.text}
    }
    const rows=make(items,item)
    const out=Buffer.alloc(size)
    head.copy(out)
    out.writeUInt16LE(rows.length,8)
    let pos=head.length
    for(const {prefix,text} of rows){
      pos=(pos+3)&~3
      const record=Buffer.concat([prefix,Buffer.from(text+'\0\0','utf16le')])
      assert(pos+record.length<=size,'Dialog overflow '+id)
      pos+=record.copy(out,pos)
    }
    out.copy(b,start)
    b.writeUInt32LE(pos,entry+4)
    const check=read(id).items
    assert.deepEqual(check.map(c=>[c.cid,c.type,c.text]),rows.map(c=>[c.cid,c.type,c.text]))
    const ids=check.filter(c=>c.cid!==65535).map(c=>c.cid)
    assert.equal(new Set(ids).size,ids.length)
    assert(ids.includes(1)&&ids.includes(2))
  }
  // Each page starts with four invisible markers for the other tabs.
  const buttons=(item,defaults=false)=>[item(9),...(defaults?[item(2048)]:[]),item(2),item(1)]
  const originalVideo=read(1026).items
  function clone(source,cid,text,style,type){
    const prefix=Buffer.from(source.prefix)
    prefix.writeUInt16LE(cid,16)
    if(style)prefix.writeUInt32LE(style)
    if(type)prefix.writeUInt16LE(type,20)
    return {prefix,cid,text,type:type||source.type}
  }
  const dropdown=(cid,text)=>clone(originalVideo.find(c=>c.cid===2115),cid,text)
  // Retain the actual static text records (style, alignment, font and
  // dimensions). The four 1x1 tab markers are never label prototypes.
  const caption=(c,text)=>({...c,text})
  // Reuse the Defaults button's art and font in the open center slot.
  update(1024,(a,item)=>[
    ...a.slice(0,4),
    ...a.slice(4,-4).map(c=>{
      if(c.text.startsWith('Caption toggle '))return clone(c,2903,'Movement Toggle x:345 y:332 w:128')
      if(c.cid===2090)return item(2090,'x:475 y:332 w:95')
      if(c.text.startsWith('Down '))return clone(c,2902,'Down x:120 y:263 w:100')
      return {...c,text:c.text.replace(/ +/g,' ').replace(' h:20','')}
    }),
    item(9),item(2048),clone(item(2048),2901,'x:263 y:438 w:114 h:30 Classic'),item(2),item(1)])

  update(1025,(a,item)=>[
    ...a.slice(0,4),
    caption(a[4],'Aspect Ratio x:125 y:150 w:72 h:45'),
    item(2415,' Original 4:3 x:225 y:150'),
    item(2416,' Adaptive Wide x:225 y:175'),
    ...a.slice(7,15),
    caption(a[15],'Display Mode x:400 y:150 w:72 h:45'),
    item(2411,' Windowed x:475 y:150'),item(2410,' Fullscreen x:475 y:175'),
    item(2409,' Borderless x:475 y:200'),
    caption(a[15],'Resolution x:400 y:250 w:180 h:24'),
    dropdown(2900,'x:400 y:275 w:190 h:100'),
    item(2776),...buttons(item,true)])
  update(1047,(a,item)=>[
    ...a.slice(0,4),
    item(2108,'Antialias x:135 y:225 w:130 h:24'),item(2772,'x:265 y:225'),
    item(2109,'Trilinear Filter x:135 y:250 w:130 h:24'),item(2771,'x:265 y:250'),
    item(2110,'8x Anisotropy x:135 y:275 w:130 h:24'),item(2773),
    item(2104,'Audio Output x:370 y:225 w:108 h:45'),
    item(2400,' Stereo x:480 y:225'),item(2401,' 5.1 Surround x:480 y:250'),
    item(2107,'3D Renderer x:370 y:325 w:108 h:45'),
    item(2767,' Software x:480 y:325'),item(2768,' Hardware x:480 y:350'),
    item(2777),...buttons(item,true)])
  update(1026,(a,item)=>[
    ...a.slice(0,5),
    caption(a[5],'x:32 y:170 w:580 h:24 Adjust the brightness of the game using the slider below.'),
    clone(a[9],2600,'x:62 y:199 w:18 h:194',0x50010001,132),
    caption(a[6],'x:112 y:210 w:300 h:64 Move the slider up to lighten the picture or down to darken it.'),
    caption(a[7],'x:112 y:280 w:300 h:64 The silhouette in the test box should be just visible.'),
    item(2114,'Monitor x:112 y:367 w:85 h:22'),
    dropdown(2115,'x:195 y:365 w:226 h:62'),
    item(9),clone(read(1025).items.find(c=>c.cid===2048),2048,'x:137 y:438 w:100 h:30 Defaults'),item(2),item(1)])
  update(1022,(a,item)=>a.map(c=>{
    if(c.text.includes('Sound Effects'))return {...c,text:'x:165 y:143 Effects'}
    if(c.text.includes('Midi'))return {...c,text:'x:388 y:143 MIDI'}
    if(c.text.includes('Movie'))return {...c,text:'x:255 y:143 Voice/Movie'}
    if(c.text.includes('x:307 '))return {...c,text:'x:170 y:395 Mute both'}
    if(c.cid===2303)return item(2303,'x:260 y:395')
    return {...c,text:c.text.replace(/ +/g,' ')}
  }))
}
