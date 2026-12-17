#pragma once

/**
 * 第 110 批：v141（MSVC 14.10.25017）逐字节 MATCH 的 3 个函数。
 *
 * 依据 ledger/toolchain-version-conflict-proposal.md（人类授权 AGENTS.md 附录 C 后实施）：
 * 下列函数在默认 v142 下差 1–若干条寄存器/指令选择，但在 v141 下用同一份源码逐字节复现。
 * tools/check_bytes.py 的 COMPILER_OVERRIDES 只为这 3 个地址选 v141，其它目标仍为 v142。
 *
 * | 地址 | 长度 | 函数 |
 * |---|---:|---|
 * | 0x0049CD9B | 32 | FlagState110A::update：kind==2 清 flag；kind∈{3,4,8} 置 flag=1 |
 * | 0x0049CDBB | 32 | FlagState110B::update：同 9B，flag 在 +0x2c（kinds 字段 +0x28） |
 * | 0x0048C780 | 133 | Outer110::open_bgm：BGM 轨道 open 流程（wave->Open / ResetFile） |
 */

struct FlagState110A {
    char unknown_0[0x20];
    int kind;
    char flag;
    char unknown_1[3];
    void update();
};

struct FlagState110B {
    char unknown_0[0x28];
    int kind;
    char flag;
    char unknown_1[3];
    void update();
};

struct BgmTrack110 { char name[0x18]; int intro_size; int total_size; };
struct Outer110;
struct WaveInner110 {
    char unknown_0[8]; int ck_size; char unknown_1[0x2c - 0x0c]; int dwSize;
    char unknown_2[0x7c - 0x30]; int is_reading_from_memory; char unknown_3[0x8c - 0x80];
    void* file; BgmTrack110* track; const char* filename; char unknown_4[0x9c - 0x98]; int looped;
    void Open(const char* filename, BgmTrack110* track, Outer110* owner);
    void ResetFile(int loop, int offset);
};
struct Outer110 { char unknown_0[0x10]; WaveInner110* wave; int open_bgm(BgmTrack110* track, int offset); };
