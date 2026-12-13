#include "retail-object-actions.h"

// The 173 opcode slots are indexed by an unsigned byte at 0x005321C0.
extern "C" {
    extern unsigned char scriptBytes[], scriptByte, scriptDirty, scriptAudioFlag, songBranchPending, songAdvancePending;
    extern unsigned short scriptWords[], scriptCounter, scriptWord;
    extern short scriptDelta;
    void ApplyPendingSongBranch();
    void AdvanceSongBranch();
    void ScriptService0045E2C7();
    void StartScriptSong();
    void PauseScriptSong();
    void ResumeScriptSong();
    void StopAndReleaseScriptSong();
}
class ScriptAudio { public: void Service(); };
class ScriptFrameState { public: void Tick(); };
extern "C" ScriptAudio* scriptAudio;
extern "C" ScriptFrameState scriptState;

#pragma pack(push, 1)
class ScriptMachine {
    unsigned char active, stopped, queryingActions;
    unsigned short action, availableActions;
    unsigned selector;
    unsigned char unknown0B[4], nesting;
    unsigned char *program, *cursor, *savedCursor;
    unsigned char unknown1C[7], predicate, scriptOption, unknown25;
    int coordinateX, coordinateY;
    unsigned char unknown2E[0x95E], option98C;
    void Skip(int length) { cursor += length; }
    void Branch() { cursor = *(unsigned short*)cursor + program; }
    unsigned char* NextByte() { return cursor++; }
public:
    typedef void (ScriptMachine::*Handler)();
    unsigned char ReadByte() { return *cursor++; }
    static void SetScriptByte(unsigned char value) { scriptByte = value; }
    static void SetScriptWord(unsigned short value) { scriptWord = value; }
    static void AdjustScriptCounter(short amount) { scriptCounter += amount; scriptDirty = 1; }
    static void AdjustScriptDelta(short amount) { scriptDelta += amount; scriptDirty = 1; }
    static void SetWord(int index, unsigned short value) { scriptWords[index] = value; }
    static void SetByte(int index, unsigned char value) { scriptBytes[index] = value; }
    static unsigned char GetByte(int index) { return scriptBytes[index]; }
    static unsigned short GetWord(int index) { return scriptWords[index]; }
    unsigned char* operandAddress() { return NextByte(); }
    int resolveObject(int);
    void OfferConversationChoices(int count);
    short ReadSignedWord();
    unsigned short ReadWord();
    void Run();
    void Opcode00();
    void Opcode01();
    void Opcode02();
    void Opcode03();
    void Opcode04();
    void Opcode05();
    void Opcode06();
    void Opcode07();
    void Opcode08();
    void Opcode09();
    void Opcode0A();
    void Opcode0B();
    void Opcode0C();
    void Opcode0D();
    void Opcode0E();
    void Opcode0F();
    void Opcode10();
    void Opcode11();
    void Opcode12();
    void Opcode13();
    void Opcode14();
    void Opcode15();
    void Opcode16();
    void Opcode17();
    void Opcode18();
    void Opcode19();
    void Opcode1A();
    void Opcode1B();
    void Opcode1C();
    void Opcode1D();
    void Opcode1E();
    void Opcode1F();
    void Opcode20();
    void Opcode21();
    void Opcode22();
    void Opcode23();
    void Opcode24();
    void Opcode25();
    void Opcode26();
    void Opcode27();
    void Opcode28();
    void Opcode29();
    void Opcode2A();
    void Opcode2B();
    void Opcode2C();
    void Opcode2D();
    void Opcode2E();
    void Opcode2F();
    void Opcode30();
    void Opcode31();
    void Opcode32();
    void Opcode33();
    void Opcode34();
    void Opcode35();
    void Opcode36();
    void Opcode37();
    void Opcode38();
    void Opcode39();
    void Opcode3A();
    void Opcode3B();
    void Opcode3C();
    void Opcode3D();
    void Opcode3E();
    void Opcode3F();
    void Opcode40();
    void Opcode41();
    void Opcode42();
    void Opcode43();
    void Opcode44();
    void Opcode45();
    void Opcode46();
    void Opcode47();
    void Opcode48();
    void Opcode49();
    void Opcode4A();
    void Opcode4B();
    void Opcode4C();
    void Opcode4D();
    void Opcode4E();
    void Opcode4F();
    void Opcode50();
    void Opcode51();
    void Opcode52();
    void Opcode53();
    void Opcode54();
    void Opcode55();
    void Opcode56();
    void Opcode57();
    void Opcode58();
    void Opcode59();
    void Opcode5A();
    void Opcode5B();
    void Opcode5C();
    void Opcode5D();
    void Opcode5E();
    void Opcode5F();
    void Opcode60();
    void Opcode61();
    void Opcode62();
    void Opcode63();
    void Opcode64();
    void Opcode65();
    void Opcode66();
    void Opcode67();
    void Opcode68();
    void Opcode69();
    void Opcode6A();
    void Opcode6B();
    void Opcode6C();
    void Opcode6D();
    void Opcode6E();
    void Opcode6F();
    void Opcode70();
    void Opcode71();
    void Opcode72();
    void Opcode73();
    void Opcode74();
    void Opcode75();
    void Opcode76();
    void Opcode77();
    void Opcode78();
    void Opcode79();
    void Opcode7A();
    void Opcode7B();
    void Opcode7C();
    void Opcode7D();
    void Opcode7E();
    void Opcode7F();
    void Opcode80();
    void Opcode81();
    void Opcode82();
    void Opcode83();
    void Opcode84();
    void Opcode85();
    void Opcode86();
    void Opcode87();
    void Opcode88();
    void Opcode89();
    void Opcode8A();
    void Opcode8B();
    void Opcode8C();
    void Opcode8D();
    void Opcode8E();
    void Opcode8F();
    void Opcode90();
    void Opcode91();
    void Opcode92();
    void Opcode93();
    void Opcode94();
    void Opcode95();
    void Opcode96();
    void Opcode97();
    void Opcode98();
    void Opcode99();
    void Opcode9A();
    void Opcode9B();
    void Opcode9C();
    void Opcode9D();
    void Opcode9E();
    void Opcode9F();
    void OpcodeA0();
    void OpcodeA1();
    void OpcodeA2();
    void OpcodeA3();
    void OpcodeA4();
    void OpcodeA5();
    void OpcodeA6();
    void OpcodeA7();
    void OpcodeA8();
};
#pragma pack(pop)

extern "C" ScriptMachine::Handler scriptHandlers[];

short ScriptMachine::ReadSignedWord()
{
    short value = *(short*)cursor;
    cursor += 2;
    return value;
}

unsigned short ScriptMachine::ReadWord()
{
    unsigned short value = *(unsigned short*)cursor;
    cursor += 2;
    return value;
}

void ScriptMachine::OpcodeA8()
{
}

void ScriptMachine::Opcode83()
{
    int operand = *NextByte();
}

void ScriptMachine::Opcode33()
{
    Skip(2);
}

void ScriptMachine::Opcode6E()
{
    Skip(4);
}

void ScriptMachine::Opcode4F()
{
    Skip(10);
}

void ScriptMachine::Opcode30()
{
    OfferConversationChoices(3);
}

void ScriptMachine::Opcode31()
{
    OfferConversationChoices(4);
}

void ScriptMachine::Opcode32()
{
    OfferConversationChoices(5);
}

void ScriptMachine::Opcode46()
{
    Skip(1);
}

void ScriptMachine::Opcode74()
{
    Skip(2);
}

void ScriptMachine::Opcode73()
{
    Skip(2);
}

void ScriptMachine::Opcode1C()
{
}

void ScriptMachine::Opcode3C()
{
    int operand = *NextByte();
}

void ScriptMachine::Opcode0E()
{
    Branch();
}

void ScriptMachine::Opcode5B()
{
}

void ScriptMachine::Opcode36()
{
    availableActions = ReadWord();
}

void ScriptMachine::Opcode04()
{
    if (predicate)
        Branch();
    else
        Skip(2);
}

void ScriptMachine::Opcode38()
{
    if (*NextByte() == selector)
        Branch();
    else
        Skip(2);
}

void ScriptMachine::Opcode43()
{
    if (action == ActionClose)
        Branch();
    else
        Skip(2);
}

void ScriptMachine::Opcode05()
{
    if (action == ActionGet)
        Branch();
    else
        Skip(2);
}

void ScriptMachine::Opcode03()
{
    if (action == ActionLook)
        Branch();
    else
        Skip(2);
}

void ScriptMachine::Opcode06()
{
    if (action == ActionMove)
        Branch();
    else
        Skip(2);
}

void ScriptMachine::Opcode09()
{
    if (action == ActionOpen)
        Branch();
    else
        Skip(2);
}

void ScriptMachine::Opcode50()
{
    Skip(3);
}

void ScriptMachine::Opcode08()
{
    if (action == ActionTalk)
        Branch();
    else
        Skip(2);
}

void ScriptMachine::Opcode12()
{
    if (action == ActionOff)
        Branch();
    else
        Skip(2);
}

void ScriptMachine::Opcode21()
{
    if (action == ActionOn)
        Branch();
    else
        Skip(2);
}

void ScriptMachine::Opcode07()
{
    if (action == ActionInventory)
        Branch();
    else
        Skip(2);
}

void ScriptMachine::Opcode8A()
{
    option98C = 0;
}

void ScriptMachine::Opcode57()
{
    PauseScriptSong();
}

void ScriptMachine::Opcode56()
{
    StartScriptSong();
}

void ScriptMachine::Opcode6C()
{
}

void ScriptMachine::Opcode0A()
{
    Skip(2);
}

void ScriptMachine::Opcode6B()
{
}

void ScriptMachine::Opcode41()
{
    savedCursor = cursor + 2;
    Branch();
}

void ScriptMachine::Opcode58()
{
    ResumeScriptSong();
}

void ScriptMachine::Opcode00()
{
    stopped = 1;
}

void ScriptMachine::Opcode39()
{
    cursor = savedCursor;
}

void ScriptMachine::Opcode6D()
{
    Skip(2);
}

void ScriptMachine::Opcode2A()
{
}

void ScriptMachine::Opcode7F()
{
    scriptOption = *NextByte();
}

void ScriptMachine::Opcode59()
{
    StopAndReleaseScriptSong();
}

void ScriptMachine::Opcode01()
{
    Skip(2);
}

void ScriptMachine::Opcode2C()
{
}

void ScriptMachine::OpcodeA3()
{
    coordinateX = ReadSignedWord();
    coordinateY = ReadSignedWord();
}

void ScriptMachine::Opcode52()
{
}

void ScriptMachine::Opcode51()
{
    Skip(1);
}

void ScriptMachine::Opcode0C()
{
    int index = ReadWord();
    SetByte(index, *NextByte());
}

void ScriptMachine::Opcode19()
{
    if (queryingActions) stopped = 1;
}

void ScriptMachine::Opcode28()
{
    SetScriptWord(*NextByte());
}

void ScriptMachine::Opcode3B()
{
    int index = *NextByte();
    int delta = *(signed char*)NextByte();
}

void ScriptMachine::Opcode3D()
{
    int index = ReadWord();
    SetWord(index, ReadWord());
}

void ScriptMachine::Opcode47()
{
    ScriptService0045E2C7();
    stopped = 1;
}

void ScriptMachine::Opcode82()
{
    int index = ReadWord();
    SetByte(index, GetByte(ReadWord()));
}

void ScriptMachine::Opcode84()
{
    int index = *NextByte();
    // The retail handler always consumes the branch operand. VC4.2 retains
    // the unreachable relative-branch path in the unoptimized build.
    if (0) Branch(); else Skip(2);
}

void ScriptMachine::Opcode85()
{
    int index = ReadWord();
    Skip(1);
}

void ScriptMachine::Opcode8B()
{
    SetScriptByte(*NextByte());
}

void ScriptMachine::Opcode8E()
{
    int index = *NextByte();
    int delta = *(signed char*)NextByte();
}

extern "C" {
ScriptMachine::Handler scriptHandlers[] = {
    &ScriptMachine::Opcode00,
    &ScriptMachine::Opcode01,
    &ScriptMachine::Opcode02,
    &ScriptMachine::Opcode03,
    &ScriptMachine::Opcode04,
    &ScriptMachine::Opcode05,
    &ScriptMachine::Opcode06,
    &ScriptMachine::Opcode07,
    &ScriptMachine::Opcode08,
    &ScriptMachine::Opcode09,
    &ScriptMachine::Opcode0A,
    &ScriptMachine::Opcode0B,
    &ScriptMachine::Opcode0C,
    &ScriptMachine::Opcode0D,
    &ScriptMachine::Opcode0E,
    &ScriptMachine::Opcode0F,
    &ScriptMachine::Opcode10,
    &ScriptMachine::Opcode11,
    &ScriptMachine::Opcode12,
    &ScriptMachine::Opcode13,
    &ScriptMachine::Opcode14,
    &ScriptMachine::Opcode15,
    &ScriptMachine::Opcode16,
    &ScriptMachine::Opcode17,
    &ScriptMachine::Opcode18,
    &ScriptMachine::Opcode19,
    &ScriptMachine::Opcode1A,
    &ScriptMachine::Opcode1B,
    &ScriptMachine::Opcode1C,
    &ScriptMachine::Opcode1D,
    &ScriptMachine::Opcode1E,
    &ScriptMachine::Opcode1F,
    &ScriptMachine::Opcode20,
    &ScriptMachine::Opcode21,
    &ScriptMachine::Opcode22,
    &ScriptMachine::Opcode23,
    &ScriptMachine::Opcode24,
    &ScriptMachine::Opcode25,
    &ScriptMachine::Opcode26,
    &ScriptMachine::Opcode27,
    &ScriptMachine::Opcode28,
    &ScriptMachine::Opcode29,
    &ScriptMachine::Opcode2A,
    &ScriptMachine::Opcode2B,
    &ScriptMachine::Opcode2C,
    &ScriptMachine::Opcode2D,
    &ScriptMachine::Opcode2E,
    &ScriptMachine::Opcode2F,
    &ScriptMachine::Opcode30,
    &ScriptMachine::Opcode31,
    &ScriptMachine::Opcode32,
    &ScriptMachine::Opcode33,
    &ScriptMachine::Opcode34,
    &ScriptMachine::Opcode35,
    &ScriptMachine::Opcode36,
    &ScriptMachine::Opcode37,
    &ScriptMachine::Opcode38,
    &ScriptMachine::Opcode39,
    &ScriptMachine::Opcode3A,
    &ScriptMachine::Opcode3B,
    &ScriptMachine::Opcode3C,
    &ScriptMachine::Opcode3D,
    &ScriptMachine::Opcode3E,
    &ScriptMachine::Opcode3F,
    &ScriptMachine::Opcode40,
    &ScriptMachine::Opcode41,
    &ScriptMachine::Opcode42,
    &ScriptMachine::Opcode43,
    &ScriptMachine::Opcode44,
    &ScriptMachine::Opcode45,
    &ScriptMachine::Opcode46,
    &ScriptMachine::Opcode47,
    &ScriptMachine::Opcode48,
    &ScriptMachine::Opcode49,
    &ScriptMachine::Opcode4A,
    &ScriptMachine::Opcode4B,
    &ScriptMachine::Opcode4C,
    &ScriptMachine::Opcode4D,
    &ScriptMachine::Opcode4E,
    &ScriptMachine::Opcode4F,
    &ScriptMachine::Opcode50,
    &ScriptMachine::Opcode51,
    &ScriptMachine::Opcode52,
    &ScriptMachine::Opcode53,
    &ScriptMachine::Opcode54,
    &ScriptMachine::Opcode55,
    &ScriptMachine::Opcode56,
    &ScriptMachine::Opcode57,
    &ScriptMachine::Opcode58,
    &ScriptMachine::Opcode59,
    &ScriptMachine::Opcode5A,
    &ScriptMachine::Opcode5B,
    &ScriptMachine::Opcode5C,
    &ScriptMachine::Opcode5D,
    &ScriptMachine::Opcode5E,
    &ScriptMachine::Opcode5F,
    &ScriptMachine::Opcode60,
    &ScriptMachine::Opcode61,
    &ScriptMachine::Opcode62,
    &ScriptMachine::Opcode63,
    &ScriptMachine::Opcode64,
    &ScriptMachine::Opcode65,
    &ScriptMachine::Opcode66,
    &ScriptMachine::Opcode67,
    &ScriptMachine::Opcode68,
    &ScriptMachine::Opcode69,
    &ScriptMachine::Opcode6A,
    &ScriptMachine::Opcode6B,
    &ScriptMachine::Opcode6C,
    &ScriptMachine::Opcode6D,
    &ScriptMachine::Opcode6E,
    &ScriptMachine::Opcode6F,
    &ScriptMachine::Opcode70,
    &ScriptMachine::Opcode71,
    &ScriptMachine::Opcode72,
    &ScriptMachine::Opcode73,
    &ScriptMachine::Opcode74,
    &ScriptMachine::Opcode75,
    &ScriptMachine::Opcode76,
    &ScriptMachine::Opcode77,
    &ScriptMachine::Opcode78,
    &ScriptMachine::Opcode79,
    &ScriptMachine::Opcode7A,
    &ScriptMachine::Opcode7B,
    &ScriptMachine::Opcode7C,
    &ScriptMachine::Opcode7D,
    &ScriptMachine::Opcode7E,
    &ScriptMachine::Opcode7F,
    &ScriptMachine::Opcode80,
    &ScriptMachine::Opcode81,
    &ScriptMachine::Opcode82,
    &ScriptMachine::Opcode83,
    &ScriptMachine::Opcode84,
    &ScriptMachine::Opcode85,
    &ScriptMachine::Opcode86,
    &ScriptMachine::Opcode87,
    &ScriptMachine::Opcode88,
    &ScriptMachine::Opcode89,
    &ScriptMachine::Opcode8A,
    &ScriptMachine::Opcode8B,
    &ScriptMachine::Opcode8C,
    &ScriptMachine::Opcode8D,
    &ScriptMachine::Opcode8E,
    &ScriptMachine::Opcode8F,
    &ScriptMachine::Opcode90,
    &ScriptMachine::Opcode91,
    &ScriptMachine::Opcode92,
    &ScriptMachine::Opcode93,
    &ScriptMachine::Opcode94,
    &ScriptMachine::Opcode95,
    &ScriptMachine::Opcode96,
    &ScriptMachine::Opcode97,
    &ScriptMachine::Opcode98,
    &ScriptMachine::Opcode99,
    &ScriptMachine::Opcode9A,
    &ScriptMachine::Opcode9B,
    &ScriptMachine::Opcode9C,
    &ScriptMachine::Opcode9D,
    &ScriptMachine::Opcode9E,
    &ScriptMachine::Opcode9F,
    &ScriptMachine::OpcodeA0,
    &ScriptMachine::OpcodeA1,
    &ScriptMachine::OpcodeA2,
    &ScriptMachine::OpcodeA3,
    &ScriptMachine::OpcodeA4,
    &ScriptMachine::OpcodeA5,
    &ScriptMachine::OpcodeA6,
    &ScriptMachine::OpcodeA7,
    &ScriptMachine::OpcodeA8,
    &ScriptMachine::OpcodeA8,
    &ScriptMachine::OpcodeA8,
    &ScriptMachine::OpcodeA8,
    &ScriptMachine::OpcodeA8,
};
}

static inline unsigned char ReadAudioFlag() { return scriptAudioFlag; }

void ScriptMachine::Run()
{
    active = 0;
    stopped = 0;
    if (!program || !cursor)
        return;
    if (!ReadAudioFlag())
        scriptAudio->Service();
    ++nesting;
    while (!stopped) {
        if (songBranchPending) ApplyPendingSongBranch();
        if (songAdvancePending) AdvanceSongBranch();
        scriptState.Tick();
        unsigned char opcode = ReadByte();
        Handler execute = scriptHandlers[opcode];
        (this->*execute)();
    }
    --nesting;
}
class OpcodeScene {
public:
    void StopMotion();
    void ApplyPosition(short*);
};
class OpcodeObjectSet { public: void ResetAll(); };
class OpcodeState {
public:
    void Service48BF87();
    void SelectWord(short);
    void RestoreSavedState();
};
class ScriptOptionStore { public: void SetFirst(int); void SetSecond(int); };
class ScriptDisplayStore { public: void SetOption(int); };
class ScriptMenu { public: void Refresh(); };
extern "C" {
extern OpcodeState gameScriptState;
extern OpcodeScene* opcodeScene;
extern OpcodeObjectSet* opcodeObjects;
extern short scriptScenePosition[];
extern ScriptOptionStore* scriptOptions;
extern ScriptDisplayStore* scriptDisplay;
extern ScriptMenu* scriptMenu;
extern unsigned char songLoop, useSavedBranch, branchCount;
void ScriptService40E785(int);
void ScriptService41F08B(int,int);
}
void ScriptMachine::Opcode86() { gameScriptState.Service48BF87(); }
void ScriptMachine::Opcode53() { opcodeObjects->ResetAll(); }
void ScriptMachine::Opcode90() { opcodeScene->StopMotion(); }
void ScriptMachine::Opcode7D() { opcodeScene->ApplyPosition(scriptScenePosition); }
void ScriptMachine::Opcode67() { gameScriptState.SelectWord(ReadSignedWord()); }
void ScriptMachine::Opcode4C() { int value = ReadWord(); ScriptService40E785(value); }
void ScriptMachine::Opcode91() { unsigned char operand = ReadByte(); }
void ScriptMachine::Opcode4B() { songLoop = useSavedBranch = branchCount = 0; StartScriptSong(); }
void ScriptMachine::Opcode9F() { gameScriptState.RestoreSavedState(); if (scriptMenu) scriptMenu->Refresh(); }
void ScriptMachine::OpcodeA0() { scriptOptions->SetFirst(*NextByte()); }
void ScriptMachine::OpcodeA1() { scriptOptions->SetSecond(*NextByte()); }
void ScriptMachine::OpcodeA6() { scriptDisplay->SetOption(*NextByte()); }
void ScriptMachine::Opcode35() { unsigned short value = ReadWord(); ScriptService41F08B(value * 100,3); }

struct SceneActions { void action40(int); void action44(int); void action45(int); };
extern "C" SceneActions* sceneActions;
struct GameState { void action1D(int,unsigned char); void action5E(int,unsigned char); };
extern "C" GameState gameState;
extern "C" unsigned char table2e[];
extern "C" unsigned char table42[];
extern "C" unsigned char table5c[];
extern "C" unsigned char table5d[];
void ScriptMachine::Opcode2E()
{
    int index = *NextByte();
    if (table2e[index] == *operandAddress()) Branch(); else Skip(2);
}

void ScriptMachine::Opcode42()
{
    int index = *NextByte();
    if (table42[index] == *operandAddress()) Branch(); else Skip(2);
}

void ScriptMachine::Opcode5C()
{
    int index = *NextByte();
    if (table5c[index] == *operandAddress()) Branch(); else Skip(2);
}

void ScriptMachine::Opcode5D()
{
    int index = *NextByte();
    if (table5d[index] == *operandAddress()) Branch(); else Skip(2);
}

void ScriptMachine::Opcode40()
{
    int index = resolveObject(ReadWord());
    if (index == -1) return;
    sceneActions->action40(index);
}

void ScriptMachine::Opcode44()
{
    int index = resolveObject(ReadWord());
    if (index == -1) return;
    sceneActions->action44(index);
}

void ScriptMachine::Opcode45()
{
    int index = resolveObject(ReadWord());
    if (index == -1) return;
    sceneActions->action45(index);
}

void ScriptMachine::Opcode1D()
{
    int index = *NextByte();
    gameState.action1D(index, *NextByte());
}

void ScriptMachine::Opcode5E()
{
    int index = *NextByte();
    gameState.action5E(index, *NextByte());
}

void ScriptMachine::Opcode63()
{
    if (0) Branch(); else Skip(2);
}

void ScriptMachine::Opcode89()
{
    if (0) Branch(); else Skip(2);
}
