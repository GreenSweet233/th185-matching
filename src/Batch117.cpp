#include "Batch117.hpp"

// ---------------------------------------------------------------------------
// 1. Holder 清除族（2 组，每组 3 个地址；8bff 序言，/O2 /hotpatch /arch:IA32）
//    word: 0x00498F24 / 0x00498F7A / 0x00498FFA（44 字节）
//    byte: 0x00498F50 / 0x00498FA6 / 0x00498FD0（42 字节）
// ---------------------------------------------------------------------------
//@witness func=0x00498F24+0x00498F7A+0x00498FFA kind=thiscall
void HolderWord117::runWord() {
    engine->takeWord(*wordPtr);
    *wordPtr = 0;
    engine->sendPair(pair->first, pair->second);
}

//@witness func=0x00498F50+0x00498FA6+0x00498FD0 kind=thiscall
void HolderByte117::runByte() {
    engine->takeByte(*bytePtr);
    *bytePtr = 0;
    engine->sendPair(pair->first, pair->second);
}

// ---------------------------------------------------------------------------
// 2. 字段初始化（0x00498E16 / 0x00498E47，各 49 字节，/O1 /hotpatch /arch:IA32）
//    `and [ecx+0x10],0 / and [ecx+0x14],0` 位于首字段写入之前（O1 顺序）。
// ---------------------------------------------------------------------------
//@witness func=0x00498E16+0x00498E47 kind=thiscall
InitObj117* InitObj117::init(int x, int y, int z, unsigned char* flag) {
    a[4] = 0;
    a[5] = 0;
    a[0] = x;
    a[2] = y;
    a[3] = z;
    a[6] = (int)flag;
    if (flag) {
        *flag = 1;
    }
    return this;
}

// ---------------------------------------------------------------------------
// 3. 节点字段写入（0x0049F117 / 0x0049F132，各 27 字节，/O2 /hotpatch /arch:IA32）
// ---------------------------------------------------------------------------
//@witness func=0x0049F117+0x0049F132 kind=cdecl
void set_node117(int* a, int b, int* c) {
    a[0] = b;
    a[1] = (int)c;
    if (c) {
        *c = b;
    }
}

// ---------------------------------------------------------------------------
// 4. 5 个全局 setter（各 15 字节，/hotpatch /arch:IA32）
// ---------------------------------------------------------------------------
//@witness func=0x0049D72A kind=cdecl
void set_4d73b0(int value) { *reinterpret_cast<int*>(0x004D73B0u) = value; }

//@witness func=0x0049DA4B kind=cdecl
void set_4d73b4(int value) { *reinterpret_cast<int*>(0x004D73B4u) = value; }

//@witness func=0x0049DED0 kind=cdecl
void set_4d73bc(int value) { *reinterpret_cast<int*>(0x004D73BCu) = value; }

//@witness func=0x0049EBE4 kind=cdecl
void set_4d74f8(int value) { *reinterpret_cast<int*>(0x004D74F8u) = value; }

//@witness func=0x0049EC2A kind=cdecl
void set_4d74fc(int value) { *reinterpret_cast<int*>(0x004D74FCu) = value; }

// ---------------------------------------------------------------------------
// 5. 异常码谓词（0x0049DD81，19 字节，/hotpatch /arch:IA32）
// ---------------------------------------------------------------------------
//@witness func=0x0049DD81 kind=cdecl
int is_msvc_exception117(unsigned code) {
    return (code == 0xE06D7363u);
}
