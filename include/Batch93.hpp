#pragma once

/**
 * 第 93 批：Player::start_stage_options（0x0041CB00，120B，/O2）。
 * 清除 stage-ended 标志，重置两组选项的 interrupt tree，并清零计时。
 */

struct OptionRec93 {
    int id_a;
    int id_b;
    char rest[0xf8];
};

struct Player93 {
    char unknown_0[0x730];
    OptionRec93 main_options[4];
    OptionRec93 subseason_options[12];
    char unknown_1[0x4809c - 0x1730];
    int flags;
    char unknown_2[0x480e8 - 0x480a0];
    int time_since_stage_end;
    void start_stage_options();
};
