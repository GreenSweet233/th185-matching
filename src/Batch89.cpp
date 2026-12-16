#include "Batch89.hpp"

extern "C" int __cdecl compare4_495fc0(const char* left, const char* right, unsigned int count);

// ===========================================================================
// WAV 块解析（0x00478E70，88 字节，/O2）
// ===========================================================================
//@witness func=0x00478E70 kind=free
void* __fastcall get_wav_chunk_478e70(unsigned char* data, const char* tag, int* chunk_size, unsigned int size) {
    for (; size != 0; ) {
        *chunk_size = *(int*)(data + 4);
        if (compare4_495fc0((char*)data, tag, 4) == 0) return (void*)(data + 8);
        size -= (unsigned int)(*chunk_size + 8);
        data += *chunk_size + 8;
    }
    return 0;
}
