// ==== AddFriendCallBack @ 10021cb30 ====

/* DlgFriendList::AddFriendCallBack(std::string) */

void __thiscall DlgFriendList::AddFriendCallBack(DlgFriendList *this,undefined8 *param_2)

{
  size_t sVar1;
  ulong uVar2;
  int iVar3;
  DlgFriendList *pDVar4;
  undefined8 *puVar5;
  char *pcVar6;
  undefined8 uVar7;
  DlgFriendList *pDVar8;
  ulong uVar9;
  void *local_180;
  undefined8 uStack_178;
  long local_170;
  char local_160 [264];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  pDVar8 = *(DlgFriendList **)(this + 0x310);
  if (pDVar8 != this + 0x308) {
    uVar2 = param_2[1];
    puVar5 = (void *)*param_2;
    if (-1 < (char)*(byte *)((long)param_2 + 0x17)) {
      uVar2 = (ulong)*(byte *)((long)param_2 + 0x17);
      puVar5 = param_2;
    }
    do {
      uVar9 = (ulong)(char)pDVar8[0x2f];
      if ((long)uVar9 < 0) {
        pDVar4 = *(DlgFriendList **)(pDVar8 + 0x18);
        uVar9 = *(ulong *)(pDVar8 + 0x20);
      }
      else {
        pDVar4 = pDVar8 + 0x18;
      }
      sVar1 = uVar2;
      if (uVar9 <= uVar2) {
        sVar1 = uVar9;
      }
      iVar3 = _memcmp(pDVar4,puVar5,sVar1);
      if (uVar9 == uVar2 && iVar3 == 0) goto LAB_10021cd10;
      pDVar8 = *(DlgFriendList **)(pDVar8 + 8);
    } while (pDVar8 != this + 0x308);
  }
  uVar7 = *(undefined8 *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
  puVar5 = operator_new(0x40);
  if (*(char *)((long)param_2 + 0x17) < '\0') {
    FUN_10000f614(&local_180,*param_2,param_2[1]);
  }
  else {
    uStack_178 = param_2[1];
    local_180 = (void *)*param_2;
    local_170 = param_2[2];
  }
  *puVar5 = &PTR_FUN_100e81fb8;
  puVar5[1] = MsgBoxCallBack_AddFriend;
  puVar5[2] = 0;
  puVar5[3] = this;
  if (local_170 < 0) {
    FUN_10000f614(puVar5 + 4,local_180,uStack_178);
    *(undefined1 *)(puVar5 + 7) = 1;
    if (local_170 < 0) {
      operator_delete(local_180);
    }
  }
  else {
    puVar5[5] = uStack_178;
    puVar5[4] = local_180;
    puVar5[6] = local_170;
    *(undefined1 *)(puVar5 + 7) = 1;
  }
  local_160[0xe8] = '\0';
  local_160[0xe9] = '\0';
  local_160[0xea] = '\0';
  local_160[0xeb] = '\0';
  local_160[0xec] = '\0';
  local_160[0xed] = '\0';
  local_160[0xee] = '\0';
  local_160[0xef] = '\0';
  local_160[0xe0] = '\0';
  local_160[0xe1] = '\0';
  local_160[0xe2] = '\0';
  local_160[0xe3] = '\0';
  local_160[0xe4] = '\0';
  local_160[0xe5] = '\0';
  local_160[0xe6] = '\0';
  local_160[0xe7] = '\0';
  local_160[0xf8] = '\0';
  local_160[0xf9] = '\0';
  local_160[0xfa] = '\0';
  local_160[0xfb] = '\0';
  local_160[0xfc] = '\0';
  local_160[0xfd] = '\0';
  local_160[0xfe] = '\0';
  local_160[0xff] = '\0';
  local_160[0xf0] = '\0';
  local_160[0xf1] = '\0';
  local_160[0xf2] = '\0';
  local_160[0xf3] = '\0';
  local_160[0xf4] = '\0';
  local_160[0xf5] = '\0';
  local_160[0xf6] = '\0';
  local_160[0xf7] = '\0';
  local_160[200] = '\0';
  local_160[0xc9] = '\0';
  local_160[0xca] = '\0';
  local_160[0xcb] = '\0';
  local_160[0xcc] = '\0';
  local_160[0xcd] = '\0';
  local_160[0xce] = '\0';
  local_160[0xcf] = '\0';
  local_160[0xc0] = '\0';
  local_160[0xc1] = '\0';
  local_160[0xc2] = '\0';
  local_160[0xc3] = '\0';
  local_160[0xc4] = '\0';
  local_160[0xc5] = '\0';
  local_160[0xc6] = '\0';
  local_160[199] = '\0';
  local_160[0xd8] = '\0';
  local_160[0xd9] = '\0';
  local_160[0xda] = '\0';
  local_160[0xdb] = '\0';
  local_160[0xdc] = '\0';
  local_160[0xdd] = '\0';
  local_160[0xde] = '\0';
  local_160[0xdf] = '\0';
  local_160[0xd0] = '\0';
  local_160[0xd1] = '\0';
  local_160[0xd2] = '\0';
  local_160[0xd3] = '\0';
  local_160[0xd4] = '\0';
  local_160[0xd5] = '\0';
  local_160[0xd6] = '\0';
  local_160[0xd7] = '\0';
  local_160[0xa8] = '\0';
  local_160[0xa9] = '\0';
  local_160[0xaa] = '\0';
  local_160[0xab] = '\0';
  local_160[0xac] = '\0';
  local_160[0xad] = '\0';
  local_160[0xae] = '\0';
  local_160[0xaf] = '\0';
  local_160[0xa0] = '\0';
  local_160[0xa1] = '\0';
  local_160[0xa2] = '\0';
  local_160[0xa3] = '\0';
  local_160[0xa4] = '\0';
  local_160[0xa5] = '\0';
  local_160[0xa6] = '\0';
  local_160[0xa7] = '\0';
  local_160[0xb8] = '\0';
  local_160[0xb9] = '\0';
  local_160[0xba] = '\0';
  local_160[0xbb] = '\0';
  local_160[0xbc] = '\0';
  local_160[0xbd] = '\0';
  local_160[0xbe] = '\0';
  local_160[0xbf] = '\0';
  local_160[0xb0] = '\0';
  local_160[0xb1] = '\0';
  local_160[0xb2] = '\0';
  local_160[0xb3] = '\0';
  local_160[0xb4] = '\0';
  local_160[0xb5] = '\0';
  local_160[0xb6] = '\0';
  local_160[0xb7] = '\0';
  local_160[0x88] = '\0';
  local_160[0x89] = '\0';
  local_160[0x8a] = '\0';
  local_160[0x8b] = '\0';
  local_160[0x8c] = '\0';
  local_160[0x8d] = '\0';
  local_160[0x8e] = '\0';
  local_160[0x8f] = '\0';
  local_160[0x80] = '\0';
  local_160[0x81] = '\0';
  local_160[0x82] = '\0';
  local_160[0x83] = '\0';
  local_160[0x84] = '\0';
  local_160[0x85] = '\0';
  local_160[0x86] = '\0';
  local_160[0x87] = '\0';
  local_160[0x98] = '\0';
  local_160[0x99] = '\0';
  local_160[0x9a] = '\0';
  local_160[0x9b] = '\0';
  local_160[0x9c] = '\0';
  local_160[0x9d] = '\0';
  local_160[0x9e] = '\0';
  local_160[0x9f] = '\0';
  local_160[0x90] = '\0';
  local_160[0x91] = '\0';
  local_160[0x92] = '\0';
  local_160[0x93] = '\0';
  local_160[0x94] = '\0';
  local_160[0x95] = '\0';
  local_160[0x96] = '\0';
  local_160[0x97] = '\0';
  local_160[0x68] = '\0';
  local_160[0x69] = '\0';
  local_160[0x6a] = '\0';
  local_160[0x6b] = '\0';
  local_160[0x6c] = '\0';
  local_160[0x6d] = '\0';
  local_160[0x6e] = '\0';
  local_160[0x6f] = '\0';
  local_160[0x60] = '\0';
  local_160[0x61] = '\0';
  local_160[0x62] = '\0';
  local_160[99] = '\0';
  local_160[100] = '\0';
  local_160[0x65] = '\0';
  local_160[0x66] = '\0';
  local_160[0x67] = '\0';
  local_160[0x78] = '\0';
  local_160[0x79] = '\0';
  local_160[0x7a] = '\0';
  local_160[0x7b] = '\0';
  local_160[0x7c] = '\0';
  local_160[0x7d] = '\0';
  local_160[0x7e] = '\0';
  local_160[0x7f] = '\0';
  local_160[0x70] = '\0';
  local_160[0x71] = '\0';
  local_160[0x72] = '\0';
  local_160[0x73] = '\0';
  local_160[0x74] = '\0';
  local_160[0x75] = '\0';
  local_160[0x76] = '\0';
  local_160[0x77] = '\0';
  local_160[0x48] = '\0';
  local_160[0x49] = '\0';
  local_160[0x4a] = '\0';
  local_160[0x4b] = '\0';
  local_160[0x4c] = '\0';
  local_160[0x4d] = '\0';
  local_160[0x4e] = '\0';
  local_160[0x4f] = '\0';
  local_160[0x40] = '\0';
  local_160[0x41] = '\0';
  local_160[0x42] = '\0';
  local_160[0x43] = '\0';
  local_160[0x44] = '\0';
  local_160[0x45] = '\0';
  local_160[0x46] = '\0';
  local_160[0x47] = '\0';
  local_160[0x58] = '\0';
  local_160[0x59] = '\0';
  local_160[0x5a] = '\0';
  local_160[0x5b] = '\0';
  local_160[0x5c] = '\0';
  local_160[0x5d] = '\0';
  local_160[0x5e] = '\0';
  local_160[0x5f] = '\0';
  local_160[0x50] = '\0';
  local_160[0x51] = '\0';
  local_160[0x52] = '\0';
  local_160[0x53] = '\0';
  local_160[0x54] = '\0';
  local_160[0x55] = '\0';
  local_160[0x56] = '\0';
  local_160[0x57] = '\0';
  local_160[0x28] = '\0';
  local_160[0x29] = '\0';
  local_160[0x2a] = '\0';
  local_160[0x2b] = '\0';
  local_160[0x2c] = '\0';
  local_160[0x2d] = '\0';
  local_160[0x2e] = '\0';
  local_160[0x2f] = '\0';
  local_160[0x20] = '\0';
  local_160[0x21] = '\0';
  local_160[0x22] = '\0';
  local_160[0x23] = '\0';
  local_160[0x24] = '\0';
  local_160[0x25] = '\0';
  local_160[0x26] = '\0';
  local_160[0x27] = '\0';
  local_160[0x38] = '\0';
  local_160[0x39] = '\0';
  local_160[0x3a] = '\0';
  local_160[0x3b] = '\0';
  local_160[0x3c] = '\0';
  local_160[0x3d] = '\0';
  local_160[0x3e] = '\0';
  local_160[0x3f] = '\0';
  local_160[0x30] = '\0';
  local_160[0x31] = '\0';
  local_160[0x32] = '\0';
  local_160[0x33] = '\0';
  local_160[0x34] = '\0';
  local_160[0x35] = '\0';
  local_160[0x36] = '\0';
  local_160[0x37] = '\0';
  local_160[8] = '\0';
  local_160[9] = '\0';
  local_160[10] = '\0';
  local_160[0xb] = '\0';
  local_160[0xc] = '\0';
  local_160[0xd] = '\0';
  local_160[0xe] = '\0';
  local_160[0xf] = '\0';
  local_160[0] = '\0';
  local_160[1] = '\0';
  local_160[2] = '\0';
  local_160[3] = '\0';
  local_160[4] = '\0';
  local_160[5] = '\0';
  local_160[6] = '\0';
  local_160[7] = '\0';
  local_160[0x18] = '\0';
  local_160[0x19] = '\0';
  local_160[0x1a] = '\0';
  local_160[0x1b] = '\0';
  local_160[0x1c] = '\0';
  local_160[0x1d] = '\0';
  local_160[0x1e] = '\0';
  local_160[0x1f] = '\0';
  local_160[0x10] = '\0';
  local_160[0x11] = '\0';
  local_160[0x12] = '\0';
  local_160[0x13] = '\0';
  local_160[0x14] = '\0';
  local_160[0x15] = '\0';
  local_160[0x16] = '\0';
  local_160[0x17] = '\0';
  pcVar6 = (char *)CStringManager::GetString(0x76c);
  if (*(char *)((long)param_2 + 0x17) < '\0') {
    param_2 = (undefined8 *)*param_2;
  }
  _sprintf(local_160,pcVar6);
  DlgMsgBox::ShowMsg(uVar7,local_160,puVar5,6,2,0,0,0,
                     CONCAT62((uint6)((ulong)param_2 >> 0x10) & 0xffffffffff00,1),"","",0,0x10,
                     DAT_100fe7630,DAT_100fe7630,0);
LAB_10021cd10:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
