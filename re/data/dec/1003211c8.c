// ==== onClicked @ 1003211c8 ====

/* DlgVIPDesc::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgVIPDesc::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  undefined8 *puVar4;
  char *pcVar5;
  size_t sVar6;
  char ****ppppcVar7;
  uint *puVar8;
  STOREM *this;
  long lVar9;
  ulong in_stack_fffffffffffffe40;
  char ***local_178;
  size_t sStack_170;
  undefined8 local_168;
  char local_160 [264];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((ulong)(uint)param_3 == *(ulong *)(param_1 + 0x260)) {
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
                    /* WARNING: Could not recover jumptable at 0x000100321294. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
      return;
    }
    goto LAB_100321458;
  }
  iVar3 = _strcmp((char *)param_2,"panelBuy.btnBuy");
  if (iVar3 == 0) {
    puVar4 = operator_new(0x20);
    *puVar4 = &PTR_FUN_100e8e630;
    puVar4[1] = cbHandleVIPPurchase;
    puVar4[2] = 0;
    puVar4[3] = param_1;
    this = *(STOREM **)PTR_s_instance_100f7dba0;
    if (this == (STOREM *)0x0) {
      this = operator_new(0x6f8);
      STOREM::STOREM(this);
      (**(code **)(*(long *)this + 0x10))(this,0);
    }
    lVar9 = *(long *)(this + 0x268);
    if (lVar9 != 0) {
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
      pcVar5 = (char *)CStringManager::GetString(0x8c4);
      sVar6 = _strlen(pcVar5);
      if (0x7ffffffffffffff6 < sVar6) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar6 < 0x17) {
        local_168 = CONCAT17((char)sVar6,(undefined7)local_168);
        ppppcVar7 = &local_178;
      }
      else {
        uVar1 = (sVar6 & 0x7ffffffffffffff8) + 8;
        uVar2 = 0x19;
        if (uVar1 != 0x18) {
          uVar2 = uVar1;
        }
        ppppcVar7 = operator_new(uVar2);
        local_168 = uVar2 | 0x8000000000000000;
        local_178 = (char ***)ppppcVar7;
        sStack_170 = sVar6;
      }
      _memmove(ppppcVar7,pcVar5,sVar6);
      *(char *)((long)ppppcVar7 + sVar6) = '\0';
      if (*(int *)(param_1 + 600) == 1) {
        puVar8 = &DlgVIPBuy::s_VIPSilverPrice;
LAB_1003213c8:
        ppppcVar7 = (char ****)local_178;
        if (-1 < (long)local_168) {
          ppppcVar7 = &local_178;
        }
        in_stack_fffffffffffffe40 = (ulong)*puVar8;
        _sprintf(local_160,(char *)ppppcVar7);
      }
      else if (*(int *)(param_1 + 600) == 2) {
        puVar8 = &DlgVIPBuy::s_VIPGoldenPrice;
        goto LAB_1003213c8;
      }
      DlgMsgBox::ShowMsg(lVar9,local_160,puVar4,6,2,0,0,0,
                         CONCAT62((uint6)(in_stack_fffffffffffffe40 >> 0x10) & 0xffffffffff00,1),"",
                         "",0,0x10,DAT_100feeb50,DAT_100feeb50,0);
      if ((long)local_168 < 0) {
        operator_delete(local_178);
      }
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
LAB_100321458:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
