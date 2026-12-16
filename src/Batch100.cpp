#include "Batch100.hpp"

// ===========================================================================
// CWaveFile::ResetFile（0x0048C680，244 字节，/O2）
// ===========================================================================
//@witness func=0x0048C680 kind=thiscall
HRESULT CWaveFile100::ResetFile(bool loop, DWORD offset) {
    if (reading_from_memory) {
        pbDataCur = pbData;
        if (track->total_size > 0) {
            ulDataSize = track->total_size;
        }
        if (loop && track->intro_size > 0) {
            pbDataCur = pbData + track->intro_size;
        }
    } else {
        if (file == (void*)-1 || file == 0) {
            return (HRESULT)0x800401f0;
        }
        if (loop && track->intro_size > 0) {
            SetFilePointer100(file, track->start_offset + track->intro_size + g_bgm_file_offset100, 0, 0);
            ck_size = track->total_size - track->intro_size;
            return 0;
        }
        if (offset >= (unsigned int)track->total_size) {
            offset += track->intro_size - track->total_size;
        }
        SetFilePointer100(file, track->start_offset + g_bgm_file_offset100 + offset, 0, 0);
        ck_size = track->total_size - offset;
    }
    return 0;
}
