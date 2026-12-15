#include "Batch49.hpp"

// ===========================================================================
// 1. 设置 flagB28: 1 -> 1（0x0045AE80，55 字节）
// ===========================================================================
//@witness func=0x0045AE80 kind=thiscall
int StateOwner49::set1() {
    if (flagB28 != 1) {
        g_state_global_529e88->helper();
        flagB28 = 1;
        return child->doThing(0x1c, 1);
    }
    return 0;
}

// ===========================================================================
// 2. 设置 flagB28: 0 -> 0（0x0045AEC0，55 字节）
// ===========================================================================
//@witness func=0x0045AEC0 kind=thiscall
int StateOwner49::set0() {
    if (flagB28 != 0) {
        g_state_global_529e88->helper();
        flagB28 = 0;
        return child->doThing(0x1c, 0);
    }
    return 0;
}

// ===========================================================================
// 3. 设置 flagB2c: 1 -> 1（0x0045AF00，55 字节）
// ===========================================================================
//@witness func=0x0045AF00 kind=thiscall
int StateOwner49::setE() {
    if (flagB2c != 1) {
        g_state_global_529e88->helper();
        flagB2c = 1;
        return child->doThing(0xe, 1);
    }
    return 0;
}

// ===========================================================================
// 4. 设置 flagB2c: 0 -> 0（0x0045AF40，55 字节）
// ===========================================================================
//@witness func=0x0045AF40 kind=thiscall
int StateOwner49::setF() {
    if (flagB2c != 0) {
        g_state_global_529e88->helper();
        flagB2c = 0;
        return child->doThing(0xe, 0);
    }
    return 0;
}
