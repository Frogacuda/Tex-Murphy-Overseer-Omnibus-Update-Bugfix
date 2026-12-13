#pragma pack(1)
#if RETAIL_ROUTINE == 0x4b7cd5

extern "C" void endMmx()
{
    __asm {
        // EMMS is unavailable as a mnemonic in the VC4.2 inline assembler.
        _emit 0x0f
        _emit 0x77
    }
    return;
}

#endif

#if RETAIL_ROUTINE == 0x4b7ca0
extern "C" unsigned mmxAvailable;
extern "C" unsigned detectMmx()
{
    __asm {
        pushad
        mov eax,1
        // CPUID
        _emit 0x0f
        _emit 0xa2
        test edx,00800000h
        setne byte ptr [mmxAvailable]
        popad
    }
    mmxAvailable = 0;
    return mmxAvailable;
}

#endif

#if RETAIL_ROUTINE == 0x50c820
extern "C" void decodeSpanKernel();
extern "C" unsigned decodeSpan(unsigned count,const void* source,void* destination)
{
    unsigned end;
    __asm {
        push eax
        push ecx
        push esi
        push edi
        mov ecx,count
        mov esi,source
        mov edi,destination
        call decodeSpanKernel
        mov end,edi
        pop edi
        pop esi
        pop ecx
        pop eax
    }
    return end;
}
#endif

#if RETAIL_ROUTINE == 0x45789d
struct SceneRecord { char data[30]; };
extern "C" SceneRecord sceneTable[];
extern "C" int sceneNumber(unsigned);
extern "C" SceneRecord* findSceneRecord(unsigned id)
{
    int index=sceneNumber(id);
    --index;
    return &sceneTable[index];
}
#endif

#if RETAIL_ROUTINE == 0x469930
struct Area { int x, y, w, h; };
struct SceneDisplay { char prior[0x550]; Area bounds; void draw(Area); void refreshArea(unsigned); };
void SceneDisplay::refreshArea(unsigned) { draw(bounds); }
#endif

#if RETAIL_ROUTINE == 0x4446fd
struct Area { int x,y,w,h; };
struct SceneViews { Area* find(unsigned); void setBounds(unsigned,Area*); };
void SceneViews::setBounds(unsigned id,Area* bounds) { Area* target=find(id); if(target) *target=*bounds; }
#endif

#if RETAIL_ROUTINE == 0x455ca8
struct PuzzleBoard { char bytes[130]; };
struct SavedBoard { unsigned char size; signed char selection; unsigned short reserved; PuzzleBoard board; };
struct BoardView { char prefix[0x1b5]; SavedBoard* saved; char gap[0x577-0x1b9]; PuzzleBoard board; int selection; char gap2[4]; int restored; void beginLoad(); void load(); };
void BoardView::load() { beginLoad(); restored = saved->selection; board=saved->board; }
#endif

#if RETAIL_ROUTINE == 0x455cfa
struct PuzzleBoard { char bytes[130]; };
struct SavedBoard { unsigned char size; signed char selection; unsigned short reserved; PuzzleBoard board; };
struct BoardView { char prefix[0x1b5]; SavedBoard* saved; char gap[0x577-0x1b9]; PuzzleBoard board; int selection; char gap2[4]; int restored; void beginSave(); void save(); };
void BoardView::save() { beginSave(); saved->size=sizeof(PuzzleBoard); saved->selection=(signed char)selection; saved->board=board; }
#endif

#if RETAIL_ROUTINE == 0x4fd910
extern "C" char noError[], unknownError[];
struct ErrorCatalog { char* describe(int); };
char* ErrorCatalog::describe(int error) { switch(error){case 0: return noError; default: return unknownError;} }
#endif
