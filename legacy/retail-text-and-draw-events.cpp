#pragma pack(1)
#if RETAIL_ROUTINE == 0x4184d6
extern "C" void* __cdecl memset(void*,int,unsigned);
#pragma intrinsic(memset)
struct TextEntry { char prefix[0x123f]; char text[30]; int position; char pad[0x128c-0x1261]; int length; void clear(); };
void TextEntry::clear() { memset(text,32,15); text[length]=0; position=0; }
#endif

#if RETAIL_ROUTINE == 0x504578
struct Word { unsigned value; };
struct DrawEvent { char prefix[0x3d0]; int pending; float mode,x,y,w,h; void set(float,float,float,float,float); };
void DrawEvent::set(float a,float b,float c,float d,float e) { pending=1; mode=e;x=a;y=b;w=c;h=d; }
#endif
