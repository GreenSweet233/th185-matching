#include "Batch110.hpp"

extern "C" void __cdecl debug_log_48c910(const char* fmt, BgmTrack110* track, int intro_size, int total_size);

//@witness func=0x0049CD9B kind=thiscall
void FlagState110A::update() { if (kind == 2) flag = 0; if (kind == 3 || kind == 4 || kind == 8) flag = 1; }

//@witness func=0x0049CDBB kind=thiscall
void FlagState110B::update() { if (kind == 2) flag = 0; if (kind == 3 || kind == 4 || kind == 8) flag = 1; }

//@witness func=0x0048C780 kind=thiscall
int Outer110::open_bgm(BgmTrack110* track, int offset) {
    WaveInner110* wave = this->wave;
    if (wave->is_reading_from_memory != 0) return 0x80004005;
    if (wave->file == (void*)-1) {
        wave->Open(wave->filename, track, this);
        if (wave->file == (void*)-1) return 0x80004005;
    }
    wave->looped = 0;
    wave->track = track;
    debug_log_48c910("%s %d %d\n", track, track->intro_size, track->total_size);
    wave->ResetFile(0, offset);
    wave->dwSize = wave->ck_size;
    return 0;
}
