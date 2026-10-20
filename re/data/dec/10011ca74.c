// ==== GetNameWithPrefix @ 10011ca74 ====

/* Item::GetNameWithPrefix(int, int) */

void __thiscall Item::GetNameWithPrefix(Item *this,int param_1,int param_2)

{
  short *psVar1;
  undefined8 *****pppppuVar2;
  undefined *puVar3;
  undefined8 ****ppppuVar4;
  ulong uVar5;
  undefined8 *****pppppuVar6;
  short *psVar7;
  ulong *puVar8;
  ulong *in_x8;
  ulong uVar9;
  ulong uVar10;
  undefined8 ****local_4a0;
  ulong uStack_498;
  ulong local_490;
  undefined8 ****local_488;
  ulong uStack_480;
  ulong local_478;
  undefined8 ****local_470;
  ulong uStack_468;
  ulong local_460;
  undefined1 auStack_458 [1024];
  long local_58;
  
  puVar3 = PTR_m_curLang_100f7d560;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_470 = (undefined8 *****)0x0;
  uStack_468 = 0;
  local_460 = 0;
  local_488 = (undefined8 *****)0x0;
  uStack_480 = 0;
  local_478 = 0;
  CDbStringMgr<String_Item>::GetUtf8String(this,auStack_458,*(undefined4 *)PTR_m_curLang_100f7d560);
  std::string::assign((char *)&local_470);
  if (0 < param_1) {
    CDbStringMgr<String_Item>::GetUtf8String(param_1,auStack_458,*(undefined4 *)puVar3);
    std::string::assign((char *)&local_488);
    uVar5 = local_478;
    uVar10 = uStack_480;
    ppppuVar4 = local_488;
    uVar9 = uStack_480;
    pppppuVar2 = (undefined8 *****)local_488;
    if (-1 < (long)local_478) {
      uVar9 = local_478 >> 0x38;
      pppppuVar2 = &local_488;
    }
    if (2 < (long)uVar9) {
      psVar1 = (short *)((long)pppppuVar2 + uVar9);
      pppppuVar6 = pppppuVar2;
      while (psVar7 = _memchr(pppppuVar6,0x12,uVar9 - 2), psVar7 != (short *)0x0) {
        if (*psVar7 == 0x4e12 && (char)psVar7[1] == '\x13') {
          if ((psVar7 != psVar1) && ((long)psVar7 - (long)pppppuVar2 != 0xffffffffffffffff)) {
            if ((long)uVar5 < 0) {
              FUN_10000f614(&local_4a0,ppppuVar4,uVar10);
            }
            else {
              uStack_498 = uStack_480;
              local_4a0 = local_488;
              local_490 = local_478;
            }
            pppppuVar6 = (undefined8 *****)local_470;
            if (-1 < (long)local_460) {
              pppppuVar6 = &local_470;
            }
            puVar8 = (ulong *)std::string::replace
                                        ((ulong)&local_4a0,(long)psVar7 - (long)pppppuVar2,
                                         (char *)0x3,(ulong)pppppuVar6);
            if (*(char *)((long)puVar8 + 0x17) < '\0') {
              FUN_10000f614();
            }
            else {
              uVar10 = puVar8[1];
              uVar9 = *puVar8;
              in_x8[2] = puVar8[2];
              in_x8[1] = uVar10;
              *in_x8 = uVar9;
            }
            if ((long)local_490 < 0) {
              operator_delete(local_4a0);
            }
            goto LAB_10011cba8;
          }
          break;
        }
        pppppuVar6 = (undefined8 *****)((long)psVar7 + 1);
        uVar9 = (long)psVar1 - (long)pppppuVar6;
        if ((long)uVar9 < 3) break;
      }
    }
  }
  in_x8[1] = uStack_468;
  *in_x8 = (ulong)local_470;
  in_x8[2] = local_460;
  uStack_468 = 0;
  local_460 = 0;
  local_470 = (undefined8 *****)0x0;
LAB_10011cba8:
  if ((long)local_478 < 0) {
    operator_delete(local_488);
  }
  if ((long)local_460 < 0) {
    operator_delete(local_470);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
