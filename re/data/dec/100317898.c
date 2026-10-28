// ==== TradeRequest @ 100317898 ====

/* DlgTrade::TradeRequest(unsigned long long) */

void __thiscall DlgTrade::TradeRequest(DlgTrade *this,ulonglong param_1)

{
  long lVar1;
  undefined8 *puVar2;
  char *pcVar3;
  long lVar4;
  long *plVar5;
  long lVar6;
  char local_150 [264];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (((*(byte *)(*(long *)(this + 8) + 0x103) & 1) == 0) &&
     (lVar1 = ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,param_1), lVar1 != 0)) {
    lVar4 = *(long *)PTR_s_instance_100f7db78;
    lVar6 = *(long *)(*(long *)(lVar4 + 0x3b0) + 8);
    if (((((lVar6 != 0) && ((*(byte *)(lVar6 + 0x103) & 1) != 0)) ||
         ((lVar6 = *(long *)(*(long *)(lVar4 + 0x360) + 8), lVar6 != 0 &&
          ((*(byte *)(lVar6 + 0x103) & 1) != 0)))) ||
        ((lVar6 = *(long *)(*(long *)(lVar4 + 0x368) + 8), lVar6 != 0 &&
         ((*(byte *)(lVar6 + 0x103) & 1) != 0)))) ||
       ((lVar6 = *(long *)(*(long *)(lVar4 + 0x448) + 8), lVar6 != 0 &&
        (*(char *)(lVar6 + 0x103) == '\x01')))) {
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
        CGameSession::SendPlayerTradeRefuse(*(CGameSession **)PTR_s_instance_100f7da70,param_1);
        return;
      }
      goto LAB_100317a94;
    }
    lVar4 = *(long *)(lVar4 + 0x3d0);
    if (lVar4 != 0) {
      *(ulonglong *)(this + 0x3e0) = param_1;
      puVar2 = operator_new(0x20);
      *puVar2 = &PTR_FUN_100e8da30;
      puVar2[1] = MsgBoxCallback;
      puVar2[2] = 0;
      puVar2[3] = this;
      local_150[0xe8] = '\0';
      local_150[0xe9] = '\0';
      local_150[0xea] = '\0';
      local_150[0xeb] = '\0';
      local_150[0xec] = '\0';
      local_150[0xed] = '\0';
      local_150[0xee] = '\0';
      local_150[0xef] = '\0';
      local_150[0xe0] = '\0';
      local_150[0xe1] = '\0';
      local_150[0xe2] = '\0';
      local_150[0xe3] = '\0';
      local_150[0xe4] = '\0';
      local_150[0xe5] = '\0';
      local_150[0xe6] = '\0';
      local_150[0xe7] = '\0';
      local_150[0xf8] = '\0';
      local_150[0xf9] = '\0';
      local_150[0xfa] = '\0';
      local_150[0xfb] = '\0';
      local_150[0xfc] = '\0';
      local_150[0xfd] = '\0';
      local_150[0xfe] = '\0';
      local_150[0xff] = '\0';
      local_150[0xf0] = '\0';
      local_150[0xf1] = '\0';
      local_150[0xf2] = '\0';
      local_150[0xf3] = '\0';
      local_150[0xf4] = '\0';
      local_150[0xf5] = '\0';
      local_150[0xf6] = '\0';
      local_150[0xf7] = '\0';
      local_150[200] = '\0';
      local_150[0xc9] = '\0';
      local_150[0xca] = '\0';
      local_150[0xcb] = '\0';
      local_150[0xcc] = '\0';
      local_150[0xcd] = '\0';
      local_150[0xce] = '\0';
      local_150[0xcf] = '\0';
      local_150[0xc0] = '\0';
      local_150[0xc1] = '\0';
      local_150[0xc2] = '\0';
      local_150[0xc3] = '\0';
      local_150[0xc4] = '\0';
      local_150[0xc5] = '\0';
      local_150[0xc6] = '\0';
      local_150[199] = '\0';
      local_150[0xd8] = '\0';
      local_150[0xd9] = '\0';
      local_150[0xda] = '\0';
      local_150[0xdb] = '\0';
      local_150[0xdc] = '\0';
      local_150[0xdd] = '\0';
      local_150[0xde] = '\0';
      local_150[0xdf] = '\0';
      local_150[0xd0] = '\0';
      local_150[0xd1] = '\0';
      local_150[0xd2] = '\0';
      local_150[0xd3] = '\0';
      local_150[0xd4] = '\0';
      local_150[0xd5] = '\0';
      local_150[0xd6] = '\0';
      local_150[0xd7] = '\0';
      local_150[0xa8] = '\0';
      local_150[0xa9] = '\0';
      local_150[0xaa] = '\0';
      local_150[0xab] = '\0';
      local_150[0xac] = '\0';
      local_150[0xad] = '\0';
      local_150[0xae] = '\0';
      local_150[0xaf] = '\0';
      local_150[0xa0] = '\0';
      local_150[0xa1] = '\0';
      local_150[0xa2] = '\0';
      local_150[0xa3] = '\0';
      local_150[0xa4] = '\0';
      local_150[0xa5] = '\0';
      local_150[0xa6] = '\0';
      local_150[0xa7] = '\0';
      local_150[0xb8] = '\0';
      local_150[0xb9] = '\0';
      local_150[0xba] = '\0';
      local_150[0xbb] = '\0';
      local_150[0xbc] = '\0';
      local_150[0xbd] = '\0';
      local_150[0xbe] = '\0';
      local_150[0xbf] = '\0';
      local_150[0xb0] = '\0';
      local_150[0xb1] = '\0';
      local_150[0xb2] = '\0';
      local_150[0xb3] = '\0';
      local_150[0xb4] = '\0';
      local_150[0xb5] = '\0';
      local_150[0xb6] = '\0';
      local_150[0xb7] = '\0';
      local_150[0x88] = '\0';
      local_150[0x89] = '\0';
      local_150[0x8a] = '\0';
      local_150[0x8b] = '\0';
      local_150[0x8c] = '\0';
      local_150[0x8d] = '\0';
      local_150[0x8e] = '\0';
      local_150[0x8f] = '\0';
      local_150[0x80] = '\0';
      local_150[0x81] = '\0';
      local_150[0x82] = '\0';
      local_150[0x83] = '\0';
      local_150[0x84] = '\0';
      local_150[0x85] = '\0';
      local_150[0x86] = '\0';
      local_150[0x87] = '\0';
      local_150[0x98] = '\0';
      local_150[0x99] = '\0';
      local_150[0x9a] = '\0';
      local_150[0x9b] = '\0';
      local_150[0x9c] = '\0';
      local_150[0x9d] = '\0';
      local_150[0x9e] = '\0';
      local_150[0x9f] = '\0';
      local_150[0x90] = '\0';
      local_150[0x91] = '\0';
      local_150[0x92] = '\0';
      local_150[0x93] = '\0';
      local_150[0x94] = '\0';
      local_150[0x95] = '\0';
      local_150[0x96] = '\0';
      local_150[0x97] = '\0';
      local_150[0x68] = '\0';
      local_150[0x69] = '\0';
      local_150[0x6a] = '\0';
      local_150[0x6b] = '\0';
      local_150[0x6c] = '\0';
      local_150[0x6d] = '\0';
      local_150[0x6e] = '\0';
      local_150[0x6f] = '\0';
      local_150[0x60] = '\0';
      local_150[0x61] = '\0';
      local_150[0x62] = '\0';
      local_150[99] = '\0';
      local_150[100] = '\0';
      local_150[0x65] = '\0';
      local_150[0x66] = '\0';
      local_150[0x67] = '\0';
      local_150[0x78] = '\0';
      local_150[0x79] = '\0';
      local_150[0x7a] = '\0';
      local_150[0x7b] = '\0';
      local_150[0x7c] = '\0';
      local_150[0x7d] = '\0';
      local_150[0x7e] = '\0';
      local_150[0x7f] = '\0';
      local_150[0x70] = '\0';
      local_150[0x71] = '\0';
      local_150[0x72] = '\0';
      local_150[0x73] = '\0';
      local_150[0x74] = '\0';
      local_150[0x75] = '\0';
      local_150[0x76] = '\0';
      local_150[0x77] = '\0';
      local_150[0x48] = '\0';
      local_150[0x49] = '\0';
      local_150[0x4a] = '\0';
      local_150[0x4b] = '\0';
      local_150[0x4c] = '\0';
      local_150[0x4d] = '\0';
      local_150[0x4e] = '\0';
      local_150[0x4f] = '\0';
      local_150[0x40] = '\0';
      local_150[0x41] = '\0';
      local_150[0x42] = '\0';
      local_150[0x43] = '\0';
      local_150[0x44] = '\0';
      local_150[0x45] = '\0';
      local_150[0x46] = '\0';
      local_150[0x47] = '\0';
      local_150[0x58] = '\0';
      local_150[0x59] = '\0';
      local_150[0x5a] = '\0';
      local_150[0x5b] = '\0';
      local_150[0x5c] = '\0';
      local_150[0x5d] = '\0';
      local_150[0x5e] = '\0';
      local_150[0x5f] = '\0';
      local_150[0x50] = '\0';
      local_150[0x51] = '\0';
      local_150[0x52] = '\0';
      local_150[0x53] = '\0';
      local_150[0x54] = '\0';
      local_150[0x55] = '\0';
      local_150[0x56] = '\0';
      local_150[0x57] = '\0';
      local_150[0x28] = '\0';
      local_150[0x29] = '\0';
      local_150[0x2a] = '\0';
      local_150[0x2b] = '\0';
      local_150[0x2c] = '\0';
      local_150[0x2d] = '\0';
      local_150[0x2e] = '\0';
      local_150[0x2f] = '\0';
      local_150[0x20] = '\0';
      local_150[0x21] = '\0';
      local_150[0x22] = '\0';
      local_150[0x23] = '\0';
      local_150[0x24] = '\0';
      local_150[0x25] = '\0';
      local_150[0x26] = '\0';
      local_150[0x27] = '\0';
      local_150[0x38] = '\0';
      local_150[0x39] = '\0';
      local_150[0x3a] = '\0';
      local_150[0x3b] = '\0';
      local_150[0x3c] = '\0';
      local_150[0x3d] = '\0';
      local_150[0x3e] = '\0';
      local_150[0x3f] = '\0';
      local_150[0x30] = '\0';
      local_150[0x31] = '\0';
      local_150[0x32] = '\0';
      local_150[0x33] = '\0';
      local_150[0x34] = '\0';
      local_150[0x35] = '\0';
      local_150[0x36] = '\0';
      local_150[0x37] = '\0';
      local_150[8] = '\0';
      local_150[9] = '\0';
      local_150[10] = '\0';
      local_150[0xb] = '\0';
      local_150[0xc] = '\0';
      local_150[0xd] = '\0';
      local_150[0xe] = '\0';
      local_150[0xf] = '\0';
      local_150[0] = '\0';
      local_150[1] = '\0';
      local_150[2] = '\0';
      local_150[3] = '\0';
      local_150[4] = '\0';
      local_150[5] = '\0';
      local_150[6] = '\0';
      local_150[7] = '\0';
      local_150[0x18] = '\0';
      local_150[0x19] = '\0';
      local_150[0x1a] = '\0';
      local_150[0x1b] = '\0';
      local_150[0x1c] = '\0';
      local_150[0x1d] = '\0';
      local_150[0x1e] = '\0';
      local_150[0x1f] = '\0';
      local_150[0x10] = '\0';
      local_150[0x11] = '\0';
      local_150[0x12] = '\0';
      local_150[0x13] = '\0';
      local_150[0x14] = '\0';
      local_150[0x15] = '\0';
      local_150[0x16] = '\0';
      local_150[0x17] = '\0';
      pcVar3 = (char *)CStringManager::GetString(0x304);
      plVar5 = (long *)(lVar1 + 0x1d8);
      if (*(char *)(lVar1 + 0x1ef) < '\0') {
        plVar5 = (long *)*plVar5;
      }
      _sprintf(local_150,pcVar3);
      DlgMsgBox::ShowMsg(lVar4,local_150,puVar2,6,2,0,0,0,
                         CONCAT62((uint6)((ulong)plVar5 >> 0x10) & 0xffffffffff00,1),"","",0,0x10,
                         DAT_100fee330,DAT_100fee330,0);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
LAB_100317a94:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
