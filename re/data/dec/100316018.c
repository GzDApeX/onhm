// ==== UpdateItem @ 100316018 ====

/* DlgTrade::UpdateItem() */

void __thiscall DlgTrade::UpdateItem(DlgTrade *this)

{
  undefined8 ****ppppuVar1;
  uint uVar2;
  undefined *puVar3;
  undefined *puVar4;
  long lVar5;
  long lVar6;
  long lVar7;
  undefined8 in_x6;
  undefined8 in_x7;
  ulong uVar8;
  long lVar9;
  char *pcVar10;
  uint *puVar11;
  long *plVar12;
  undefined8 ***local_218;
  undefined8 uStack_210;
  long local_208;
  char local_200 [256];
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  long local_78;
  
  puVar4 = PTR_s_instance_100f7dbe0;
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
  puVar3 = PTR_s_instance_100f7db78;
  if (*(long *)(lVar5 + 0x8920) == 0) {
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x268),"",
               0,0,0);
    BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x270),"",0,0,0);
    BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x288),"",0,0,0);
    BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x290),"",0,0,0);
    BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x278),"",0,0,0);
    lVar6 = -0x210;
    lVar5 = 8;
    do {
      *(undefined8 *)(*(long *)(this + 0x360) + lVar5) = 0;
      *(undefined8 *)(*(long *)(this + 0x390) + lVar5) = 0;
      lVar7 = *(long *)(this + 0x348) + lVar6;
      BaseMenu::SetSWFText(*(BaseMenu **)(lVar7 + 0x250),*(undefined8 *)(lVar7 + 0x220),"",0,0,0);
      if (*(long *)(lVar7 + 0x228) != 0) {
        *(undefined1 *)(*(long *)(lVar7 + 0x228) + 0x103) = 0;
      }
      lVar7 = *(long *)(this + 0x378) + lVar6;
      BaseMenu::SetSWFText(*(BaseMenu **)(lVar7 + 0x250),*(undefined8 *)(lVar7 + 0x220),"",0,0,0);
      if (*(long *)(lVar7 + 0x228) != 0) {
        *(undefined1 *)(*(long *)(lVar7 + 0x228) + 0x103) = 0;
      }
      lVar5 = lVar5 + 0x10;
      lVar6 = lVar6 + 0x58;
    } while (lVar6 != 0);
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
                    /* WARNING: Could not recover jumptable at 0x0001003162c8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(long *)this + 0x88))(this,0,1);
      return;
    }
    goto LAB_1003166d8;
  }
  FUN_100204910(this + 0x2e0,*(undefined1 *)(lVar5 + 0x8990));
  local_200[0xe8] = '\0';
  local_200[0xe9] = '\0';
  local_200[0xea] = '\0';
  local_200[0xeb] = '\0';
  local_200[0xec] = '\0';
  local_200[0xed] = '\0';
  local_200[0xee] = '\0';
  local_200[0xef] = '\0';
  local_200[0xe0] = '\0';
  local_200[0xe1] = '\0';
  local_200[0xe2] = '\0';
  local_200[0xe3] = '\0';
  local_200[0xe4] = '\0';
  local_200[0xe5] = '\0';
  local_200[0xe6] = '\0';
  local_200[0xe7] = '\0';
  local_200[0xf8] = '\0';
  local_200[0xf9] = '\0';
  local_200[0xfa] = '\0';
  local_200[0xfb] = '\0';
  local_200[0xfc] = '\0';
  local_200[0xfd] = '\0';
  local_200[0xfe] = '\0';
  local_200[0xff] = '\0';
  local_200[0xf0] = '\0';
  local_200[0xf1] = '\0';
  local_200[0xf2] = '\0';
  local_200[0xf3] = '\0';
  local_200[0xf4] = '\0';
  local_200[0xf5] = '\0';
  local_200[0xf6] = '\0';
  local_200[0xf7] = '\0';
  local_200[200] = '\0';
  local_200[0xc9] = '\0';
  local_200[0xca] = '\0';
  local_200[0xcb] = '\0';
  local_200[0xcc] = '\0';
  local_200[0xcd] = '\0';
  local_200[0xce] = '\0';
  local_200[0xcf] = '\0';
  local_200[0xc0] = '\0';
  local_200[0xc1] = '\0';
  local_200[0xc2] = '\0';
  local_200[0xc3] = '\0';
  local_200[0xc4] = '\0';
  local_200[0xc5] = '\0';
  local_200[0xc6] = '\0';
  local_200[199] = '\0';
  local_200[0xd8] = '\0';
  local_200[0xd9] = '\0';
  local_200[0xda] = '\0';
  local_200[0xdb] = '\0';
  local_200[0xdc] = '\0';
  local_200[0xdd] = '\0';
  local_200[0xde] = '\0';
  local_200[0xdf] = '\0';
  local_200[0xd0] = '\0';
  local_200[0xd1] = '\0';
  local_200[0xd2] = '\0';
  local_200[0xd3] = '\0';
  local_200[0xd4] = '\0';
  local_200[0xd5] = '\0';
  local_200[0xd6] = '\0';
  local_200[0xd7] = '\0';
  local_200[0xa8] = '\0';
  local_200[0xa9] = '\0';
  local_200[0xaa] = '\0';
  local_200[0xab] = '\0';
  local_200[0xac] = '\0';
  local_200[0xad] = '\0';
  local_200[0xae] = '\0';
  local_200[0xaf] = '\0';
  local_200[0xa0] = '\0';
  local_200[0xa1] = '\0';
  local_200[0xa2] = '\0';
  local_200[0xa3] = '\0';
  local_200[0xa4] = '\0';
  local_200[0xa5] = '\0';
  local_200[0xa6] = '\0';
  local_200[0xa7] = '\0';
  local_200[0xb8] = '\0';
  local_200[0xb9] = '\0';
  local_200[0xba] = '\0';
  local_200[0xbb] = '\0';
  local_200[0xbc] = '\0';
  local_200[0xbd] = '\0';
  local_200[0xbe] = '\0';
  local_200[0xbf] = '\0';
  local_200[0xb0] = '\0';
  local_200[0xb1] = '\0';
  local_200[0xb2] = '\0';
  local_200[0xb3] = '\0';
  local_200[0xb4] = '\0';
  local_200[0xb5] = '\0';
  local_200[0xb6] = '\0';
  local_200[0xb7] = '\0';
  local_200[0x88] = '\0';
  local_200[0x89] = '\0';
  local_200[0x8a] = '\0';
  local_200[0x8b] = '\0';
  local_200[0x8c] = '\0';
  local_200[0x8d] = '\0';
  local_200[0x8e] = '\0';
  local_200[0x8f] = '\0';
  local_200[0x80] = '\0';
  local_200[0x81] = '\0';
  local_200[0x82] = '\0';
  local_200[0x83] = '\0';
  local_200[0x84] = '\0';
  local_200[0x85] = '\0';
  local_200[0x86] = '\0';
  local_200[0x87] = '\0';
  local_200[0x98] = '\0';
  local_200[0x99] = '\0';
  local_200[0x9a] = '\0';
  local_200[0x9b] = '\0';
  local_200[0x9c] = '\0';
  local_200[0x9d] = '\0';
  local_200[0x9e] = '\0';
  local_200[0x9f] = '\0';
  local_200[0x90] = '\0';
  local_200[0x91] = '\0';
  local_200[0x92] = '\0';
  local_200[0x93] = '\0';
  local_200[0x94] = '\0';
  local_200[0x95] = '\0';
  local_200[0x96] = '\0';
  local_200[0x97] = '\0';
  local_200[0x78] = '\0';
  local_200[0x79] = '\0';
  local_200[0x7a] = '\0';
  local_200[0x7b] = '\0';
  local_200[0x7c] = '\0';
  local_200[0x7d] = '\0';
  local_200[0x7e] = '\0';
  local_200[0x7f] = '\0';
  local_200[0x70] = '\0';
  local_200[0x71] = '\0';
  local_200[0x72] = '\0';
  local_200[0x73] = '\0';
  local_200[0x74] = '\0';
  local_200[0x75] = '\0';
  local_200[0x76] = '\0';
  local_200[0x77] = '\0';
  local_200[0x58] = '\0';
  local_200[0x59] = '\0';
  local_200[0x5a] = '\0';
  local_200[0x5b] = '\0';
  local_200[0x5c] = '\0';
  local_200[0x5d] = '\0';
  local_200[0x5e] = '\0';
  local_200[0x5f] = '\0';
  local_200[0x50] = '\0';
  local_200[0x51] = '\0';
  local_200[0x52] = '\0';
  local_200[0x53] = '\0';
  local_200[0x54] = '\0';
  local_200[0x55] = '\0';
  local_200[0x56] = '\0';
  local_200[0x57] = '\0';
  local_200[0x68] = '\0';
  local_200[0x69] = '\0';
  local_200[0x6a] = '\0';
  local_200[0x6b] = '\0';
  local_200[0x6c] = '\0';
  local_200[0x6d] = '\0';
  local_200[0x6e] = '\0';
  local_200[0x6f] = '\0';
  local_200[0x60] = '\0';
  local_200[0x61] = '\0';
  local_200[0x62] = '\0';
  local_200[99] = '\0';
  local_200[100] = '\0';
  local_200[0x65] = '\0';
  local_200[0x66] = '\0';
  local_200[0x67] = '\0';
  local_200[0x38] = '\0';
  local_200[0x39] = '\0';
  local_200[0x3a] = '\0';
  local_200[0x3b] = '\0';
  local_200[0x3c] = '\0';
  local_200[0x3d] = '\0';
  local_200[0x3e] = '\0';
  local_200[0x3f] = '\0';
  local_200[0x30] = '\0';
  local_200[0x31] = '\0';
  local_200[0x32] = '\0';
  local_200[0x33] = '\0';
  local_200[0x34] = '\0';
  local_200[0x35] = '\0';
  local_200[0x36] = '\0';
  local_200[0x37] = '\0';
  local_200[0x48] = '\0';
  local_200[0x49] = '\0';
  local_200[0x4a] = '\0';
  local_200[0x4b] = '\0';
  local_200[0x4c] = '\0';
  local_200[0x4d] = '\0';
  local_200[0x4e] = '\0';
  local_200[0x4f] = '\0';
  local_200[0x40] = '\0';
  local_200[0x41] = '\0';
  local_200[0x42] = '\0';
  local_200[0x43] = '\0';
  local_200[0x44] = '\0';
  local_200[0x45] = '\0';
  local_200[0x46] = '\0';
  local_200[0x47] = '\0';
  local_200[0x18] = '\0';
  local_200[0x19] = '\0';
  local_200[0x1a] = '\0';
  local_200[0x1b] = '\0';
  local_200[0x1c] = '\0';
  local_200[0x1d] = '\0';
  local_200[0x1e] = '\0';
  local_200[0x1f] = '\0';
  local_200[0x10] = '\0';
  local_200[0x11] = '\0';
  local_200[0x12] = '\0';
  local_200[0x13] = '\0';
  local_200[0x14] = '\0';
  local_200[0x15] = '\0';
  local_200[0x16] = '\0';
  local_200[0x17] = '\0';
  local_200[0x28] = '\0';
  local_200[0x29] = '\0';
  local_200[0x2a] = '\0';
  local_200[0x2b] = '\0';
  local_200[0x2c] = '\0';
  local_200[0x2d] = '\0';
  local_200[0x2e] = '\0';
  local_200[0x2f] = '\0';
  local_200[0x20] = '\0';
  local_200[0x21] = '\0';
  local_200[0x22] = '\0';
  local_200[0x23] = '\0';
  local_200[0x24] = '\0';
  local_200[0x25] = '\0';
  local_200[0x26] = '\0';
  local_200[0x27] = '\0';
  local_200[8] = '\0';
  local_200[9] = '\0';
  local_200[10] = '\0';
  local_200[0xb] = '\0';
  local_200[0xc] = '\0';
  local_200[0xd] = '\0';
  local_200[0xe] = '\0';
  local_200[0xf] = '\0';
  local_200[0] = '\0';
  local_200[1] = '\0';
  local_200[2] = '\0';
  local_200[3] = '\0';
  local_200[4] = '\0';
  local_200[5] = '\0';
  local_200[6] = '\0';
  local_200[7] = '\0';
  local_218 = (undefined8 ****)0x0;
  uStack_210 = 0;
  local_208 = 0;
  lVar7 = ObjectMgr::GetUnit(*(ObjectMgr **)puVar4,*(ulonglong *)(lVar6 + 0x8998));
  if (lVar7 != 0) {
    std::string::assign((char *)&local_218);
  }
  puVar3 = PTR_s_instance_100f7db78;
  uVar2 = *(uint *)(lVar5 + 0x8928);
  uVar8 = (ulong)uVar2 / 10000;
  if (uVar2 >> 4 < 0x271) {
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x268),"",
               0,0,0);
    if (99 < uVar2 % 10000) goto LAB_1003162f8;
    pcVar10 = "";
  }
  else {
    _sprintf(local_200,"%d");
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x268),local_200,0,0,0,in_x6
               ,in_x7,uVar8);
LAB_1003162f8:
    pcVar10 = local_200;
    _sprintf(local_200,"%d");
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x270),pcVar10,0,0,0);
  uVar2 = *(uint *)(lVar6 + 0x89a0);
  uVar8 = (ulong)uVar2 / 10000;
  if (uVar2 >> 4 < 0x271) {
    *(undefined1 *)(*(long *)(this + 0x2c0) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 0;
    if (99 < uVar2 % 10000) goto LAB_1003163d4;
    *(undefined1 *)(*(long *)(this + 0x2c8) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x290) + 0x103) = 0;
  }
  else {
    *(undefined1 *)(*(long *)(this + 0x2c0) + 0x103) = 1;
    *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 1;
    _sprintf(local_200,"%d");
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x288),local_200,0,0,0,in_x6
               ,in_x7,uVar8);
LAB_1003163d4:
    uVar8 = (ulong)((uVar2 % 10000) / 100);
    *(undefined1 *)(*(long *)(this + 0x2c8) + 0x103) = 1;
    *(undefined1 *)(*(long *)(this + 0x290) + 0x103) = 1;
    _sprintf(local_200,"%d");
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x290),local_200,0,0,0,in_x6
               ,in_x7,uVar8);
  }
  ppppuVar1 = (undefined8 ****)local_218;
  if (-1 < local_208) {
    ppppuVar1 = &local_218;
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar3 + 8),*(undefined8 *)(this + 0x278),ppppuVar1,0,0,0);
  lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
  lVar7 = *(long *)(lVar7 + 0x8900);
  puVar11 = (uint *)(lVar5 + 0x892c);
  plVar12 = (long *)(lVar6 + 0x89a8);
  lVar6 = -0x210;
  lVar5 = 8;
  do {
    lVar9 = *(long *)(this + 0x348) + lVar6;
    BaseMenu::SetSWFText(*(BaseMenu **)(lVar9 + 0x250),*(undefined8 *)(lVar9 + 0x220),"",0,0,0);
    if (*(long *)(lVar9 + 0x228) != 0) {
      *(undefined1 *)(*(long *)(lVar9 + 0x228) + 0x103) = 0;
    }
    lVar9 = *(long *)(this + 0x378) + lVar6;
    BaseMenu::SetSWFText(*(BaseMenu **)(lVar9 + 0x250),*(undefined8 *)(lVar9 + 0x220),"",0,0,0);
    if (*(long *)(lVar9 + 0x228) != 0) {
      *(undefined1 *)(*(long *)(lVar9 + 0x228) + 0x103) = 0;
    }
    if ((*puVar11 - 0x15 < 0x78) &&
       (lVar9 = *(long *)(lVar7 + 0x70 + (ulong)*puVar11 * 8), lVar9 != 0)) {
      *(ulong *)(*(long *)(this + 0x360) + lVar5) = (ulong)*(uint *)(lVar9 + 0x24);
      uVar2 = *(uint *)(*(long *)(lVar9 + 0x18) + 0xc);
      uVar8 = (ulong)uVar2;
      lVar9 = *(long *)(this + 0x348);
      if (uVar2 < 2) {
        lVar9 = lVar9 + lVar6;
        BaseMenu::SetSWFText(*(BaseMenu **)(lVar9 + 0x250),*(undefined8 *)(lVar9 + 0x220),"",0,0,0);
        if (*(long *)(lVar9 + 0x228) != 0) {
          *(undefined1 *)(*(long *)(lVar9 + 0x228) + 0x103) = 0;
        }
      }
      else {
        uStack_98 = 0;
        local_a0 = 0;
        uStack_88 = 0;
        uStack_90 = 0;
        uStack_b8 = 0;
        local_c0 = 0;
        uStack_a8 = 0;
        uStack_b0 = 0;
        uStack_d8 = 0;
        local_e0 = 0;
        uStack_c8 = 0;
        uStack_d0 = 0;
        uStack_f8 = 0;
        local_100 = 0;
        uStack_e8 = 0;
        uStack_f0 = 0;
        _snprintf((char *)&local_100,0x80,"%u");
        lVar9 = lVar9 + lVar6;
        BaseMenu::SetSWFText
                  (*(BaseMenu **)(lVar9 + 0x250),*(undefined8 *)(lVar9 + 0x220),&local_100,0,0,0,
                   in_x6,in_x7,uVar8);
        if (*(long *)(lVar9 + 0x228) != 0) {
          *(undefined1 *)(*(long *)(lVar9 + 0x228) + 0x103) = 1;
        }
      }
    }
    lVar9 = *plVar12;
    if (lVar9 != 0) {
      *(ulong *)(*(long *)(this + 0x390) + lVar5) = (ulong)*(uint *)(lVar9 + 0x24);
      uVar2 = *(uint *)(*(long *)(lVar9 + 0x18) + 0xc);
      uVar8 = (ulong)uVar2;
      lVar9 = *(long *)(this + 0x378);
      if (uVar2 < 2) {
        lVar9 = lVar9 + lVar6;
        BaseMenu::SetSWFText(*(BaseMenu **)(lVar9 + 0x250),*(undefined8 *)(lVar9 + 0x220),"",0,0,0);
        if (*(long *)(lVar9 + 0x228) != 0) {
          *(undefined1 *)(*(long *)(lVar9 + 0x228) + 0x103) = 0;
        }
      }
      else {
        uStack_98 = 0;
        local_a0 = 0;
        uStack_88 = 0;
        uStack_90 = 0;
        uStack_b8 = 0;
        local_c0 = 0;
        uStack_a8 = 0;
        uStack_b0 = 0;
        uStack_d8 = 0;
        local_e0 = 0;
        uStack_c8 = 0;
        uStack_d0 = 0;
        uStack_f8 = 0;
        local_100 = 0;
        uStack_e8 = 0;
        uStack_f0 = 0;
        _snprintf((char *)&local_100,0x80,"%u");
        lVar9 = lVar9 + lVar6;
        BaseMenu::SetSWFText
                  (*(BaseMenu **)(lVar9 + 0x250),*(undefined8 *)(lVar9 + 0x220),&local_100,0,0,0,
                   in_x6,in_x7,uVar8);
        if (*(long *)(lVar9 + 0x228) != 0) {
          *(undefined1 *)(*(long *)(lVar9 + 0x228) + 0x103) = 1;
        }
      }
    }
    plVar12 = plVar12 + 1;
    puVar11 = puVar11 + 1;
    lVar5 = lVar5 + 0x10;
    lVar6 = lVar6 + 0x58;
  } while (lVar6 != 0);
  if (local_208 < 0) {
    operator_delete(local_218);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
    return;
  }
LAB_1003166d8:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
