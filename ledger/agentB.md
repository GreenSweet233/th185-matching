# AgentB-01 高地址匹配

基线为 `52e4e7a`。本批 P1 为 3/3。完整翻译单元编译两次，按符号回填 COFF 重定位后，378/378 字节一致。

| 地址（降序） | CRT 名称 | 字节 | MSVC flags | P1 |
|---|---|---:|---|---|
| 0x004AB34B | _filter_x86_sse2_floating_point_exception_default | 120 | /MT /O1 /GS- /Oy- | MATCH |
| 0x004AAC0E | _fpclass | 164 | /MT /O1 /Oi /GS- /Oy- /hotpatch /arch:IA32 | MATCH |
| 0x004AABB0 | _sptype | 94 | /MT /O1 /Oi /GS- /Oy- /hotpatch /arch:IA32 | MATCH |

升序为 0x004AABB0, 0x004AAC0E, 0x004AB34B。以上 flags 供主 agent 合并。应用 flags 前，全仓默认 P1 不能作为本批的复现命令。

全树门禁为 G1 PASS, G3 FAIL, G4 PASS, G6 PASS。G3 的失败地址为 0x004914BA, 0x004A0671, 0x004A3633，本批三个函数的结构检查均通过。逐地址指令数、重定位、SHA-256、行为用例数和门禁详情见 [证据](../evidence/B01-agentB-reverse.json)。

重新同步后，上游已声明 0x004AA9E2 和 0x004AA6C9，已从本批撤下。保留地址继续跳过。高区仍有 216 个符合筛选条件的未声明目标。0x004ACE0E 的库片段比推定范围短 6 字节。0x004AB29B 的 wcschr 候选为 169/176 字节。两者均保留为未匹配。
