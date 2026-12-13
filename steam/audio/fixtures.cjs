// Offline test input from the game's DATA/SOUND. No vendor codec is loaded.
// Follows the mono, 16-bit case of OVERSEER.EXE 004F3BBC.
const fs=require('fs'),path=require('path');
function block(data) {
    let bit=0;
    function get(n) {
        if(n<1 || n>16 || bit+n>data.length*8)throw Error('invalid SQSH bit count');
        let v=0;
        for(let i=0;i<n;i++,bit++)v|=((data[bit>>3]>>(bit&7))&1)<<i;
        return v;
    }
    if(get(4)&6)throw Error('not mono 16-bit');
    let shift=get(4),width=get(4)+1,last=get(16);
    const pcm=Buffer.alloc(8192);
    let end=0;
    function append(){
        if(end>=pcm.length)throw Error('oversized SQSH block');
        pcm.writeUInt16LE((last<<shift)&65535,end);end+=2;
    }
    append();
    for(;;){
        const value=get(width),sign=1<<(width-1);
        const sample=width===16?value:last+((value^sign)-sign);
        if(value===sign){
            const op=get(2);
            if(op===1){width++;continue;}
            if(op===2){width--;continue;}
            if(op===0){
                const code=get(4);
                if(!code)return pcm.subarray(0,end);
                if(code===1){for(let i=get(8);i;i--)append();}
                else width=code+1;
                continue;
            }
        }
        last=sample&65535;append();
    }
}
function decode(file){
    const src=fs.readFileSync(file);
    if(src.toString('ascii',0,4)!=='SQSH'||src.toString('ascii',8,16)!=='WAVEfmt '||
       src.readUInt16LE(22)!==1||src.readUInt32LE(24)!==22050||src.readUInt16LE(34)!==16||
       src.toString('ascii',36,40)!=='data')throw Error('unexpected header '+file);
    const parts=[],stop=src.readUInt32LE(4)+8;
    if(stop>src.length)throw Error('invalid SQSH extent');
    for(let p=44;p<stop;){
        const n=src.readUInt32LE(p);p+=4;
        if(!n||p+n>stop)throw Error('invalid packet '+file+' '+p+' '+n+' '+stop);
        parts.push(block(src.subarray(p,p+n)));p+=n;
    }
    const out=Buffer.concat(parts);
    if(out.length!==src.readUInt32LE(40))throw Error(file+' decoded '+out.length+' expected '+src.readUInt32LE(40));
    return out;
}
const dir=process.argv[2];
let bytes=0,count=0;
for(const name of fs.readdirSync(dir).filter(n=>/^SOUND\.\d+$/i.test(n))){
    const pcm=decode(path.join(dir,name));
    if(!pcm.some(Boolean))throw Error('Silent '+name);
    bytes+=pcm.length;count++;
    if(process.argv[3]&&name.toUpperCase()==='SOUND.000')fs.writeFileSync(process.argv[3],pcm);
}
if(!count)throw Error('No game cues');
console.log(count,'clips,',bytes,'decoded bytes. All lengths agree with the game headers.');
if(process.argv[4]){
    const room=decode(path.join(dir,'..','R01','R01.000'));
    fs.writeFileSync(process.argv[4],room);
    console.log('R01.000',room.length,'decoded bytes');
}
