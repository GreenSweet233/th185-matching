#pragma once

/**
 * 第 103 批：0x0041CA80，与 Batch93 的 Player93::start_stage_options（0x0041CB00）互为镜像的
 * Player 选项清理（120B，/O2）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x0041CA80` | 120 | 置 flags bit1、按 4+12 两组选项调用 interrupt_tree(id,3)、计时清零 | /O2 |
 *
 * 与 0x0041CB00 的差异仅在语义常量：bit1 改 OR（`or dword [ebx+0x4809c],2`），
 * `interrupt_tree_48a540` 的第二个实参由 2 改为 3（每处 `6a03`）。
 * 复用 Batch93 的 OptionRec93 / Player93 字段偏移（+0x734 起 4 项、+0xb34 起 12 项、
 * flags +0x4809c、time_since_stage_end +0x480e8）。
 */

struct OptionRec103 {
    int id_a;
    int id_b;
    char rest[0xf8];
};

struct Player103 {
    char unknown_0[0x730];
    OptionRec103 main_options[4];
    OptionRec103 subseason_options[12];
    char unknown_1[0x4809c - 0x1730];
    int flags;
    char unknown_2[0x480e8 - 0x480a0];
    int time_since_stage_end;
    void stop_stage_options();
};