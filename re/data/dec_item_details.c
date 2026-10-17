// ==== GetProto @ 10011ccec ====

/* Item::GetProto() */

undefined * __thiscall Item::GetProto(Item *this)

{
  undefined *puVar1;
  int iVar2;
  CTableCache *pCVar3;
  
  pCVar3 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  puVar1 = &_s_itemProto;
  iVar2 = (**(code **)(*(long *)pCVar3 + 0x18))(pCVar3,*(undefined4 *)(this + 0x24),&_s_itemProto);
  if (iVar2 == 0) {
    puVar1 = (undefined *)0x0;
  }
  return puVar1;
}



// ==== HandleItemUpdateCount @ 10004e860 ====

/* CGameSession::HandleItemUpdateCount(INetPacket&) */

void CGameSession::HandleItemUpdateCount(INetPacket *param_1)

{
  ulong uVar1;
  Object *this;
  long in_x1;
  uint in_w2;
  uint in_w8;
  ulong uVar2;
  ulong uVar3;
  ulong uVar4;
  
  uVar2 = *(ulong *)(in_x1 + 0x18);
  uVar3 = uVar2 + 4;
  uVar4 = *(ulong *)(in_x1 + 0x28);
  if (uVar3 <= uVar4) {
    in_w8 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar2);
    *(ulong *)(in_x1 + 0x18) = uVar3;
    uVar2 = uVar3;
  }
  uVar1 = uVar2 + 8;
  if (uVar1 <= uVar4) {
    uVar3 = *(ulong *)(*(long *)(in_x1 + 0x10) + uVar2);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar2 = uVar1;
  }
  if (uVar2 + 4 <= uVar4) {
    in_w2 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar2);
    *(ulong *)(in_x1 + 0x18) = uVar2 + 4;
  }
  if (((in_w8 < 0x1d1) &&
      (this = *(Object **)(*(long *)(*(long *)(param_1 + 0x5c0) + 0x8900) + (ulong)in_w8 * 8 + 0x70)
      , this != (Object *)0x0)) && (*(ulong *)(this + 8) == uVar3)) {
    Object::SetU32Value(this,3,in_w2);
    IGM::RefreshItemDlg(*(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178));
    return;
  }
  return;
}



// ==== IsBagSlot @ 100120aa8 ====

/* ItemStorage::IsBagSlot(int, int) */

bool __thiscall ItemStorage::IsBagSlot(ItemStorage *this,int param_1,int param_2)

{
  bool bVar1;
  
  if (param_2 == 1) {
    return param_1 - 0xf3U < 0x78;
  }
  if ((param_1 < 0x15) || ((bVar1 = true, 0x8c < (uint)param_1 && (0x77 < param_1 - 0xf3U)))) {
    bVar1 = false;
  }
  return bVar1;
}



// ==== FindFreeInventorySubSlot @ 100120cf4 ====

/* ItemStorage::FindFreeInventorySubSlot(ItemPrototype const*) */

ulong __thiscall ItemStorage::FindFreeInventorySubSlot(ItemStorage *this,ItemPrototype *param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  ulong uVar5;
  ulong uVar6;
  
  if (param_1 != (ItemPrototype *)0x0) {
    iVar2 = ItemPrototype::GetSlotTag(param_1);
    uVar1 = *(uint *)(&DAT_100d101bc + (long)iVar2 * 4);
    uVar6 = (ulong)uVar1;
    iVar2 = ItemPrototype::GetSlotTag(param_1);
    iVar2 = *(int *)(&DAT_100d101bc + (long)iVar2 * 4);
    iVar3 = ItemPrototype::GetSlotTag(param_1);
    if ((int)uVar1 < *(int *)(this + (long)iVar3 * 4 + 0xef8) + iVar2) {
      uVar4 = uVar1;
      if (uVar1 < 0x1d2) {
        uVar4 = 0x1d1;
      }
      uVar5 = (ulong)uVar4;
      if (0x1d0 < uVar1) {
        return uVar5;
      }
      while( true ) {
        if (*(long *)(this + uVar6 * 8 + 0x70) == 0) {
          return uVar6;
        }
        uVar6 = uVar6 + 1;
        iVar2 = ItemPrototype::GetSlotTag(param_1);
        iVar2 = *(int *)(&DAT_100d101bc + (long)iVar2 * 4);
        iVar3 = ItemPrototype::GetSlotTag(param_1);
        if ((long)(*(int *)(this + (long)iVar3 * 4 + 0xef8) + iVar2) <= (long)uVar6) break;
        if (uVar5 == uVar6) {
          return uVar5;
        }
      }
    }
  }
  return 0xffffffff;
}



// ==== FindFreeInventorySubSlot @ 100120dd0 ====

/* ItemStorage::FindFreeInventorySubSlot(unsigned int) */

ulong __thiscall ItemStorage::FindFreeInventorySubSlot(ItemStorage *this,uint param_1)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = *(uint *)(&DAT_100d101bc + (ulong)param_1 * 4);
  uVar2 = (ulong)uVar4;
  iVar3 = *(int *)(this + (ulong)param_1 * 4 + 0xef8);
  if ((int)uVar4 < (int)(iVar3 + uVar4)) {
    if (uVar4 < 0x1d2) {
      uVar4 = 0x1d1;
    }
    do {
      uVar1 = (ulong)uVar4;
      if ((uVar4 == uVar2) || (uVar1 = uVar2, *(long *)(this + uVar2 * 8 + 0x70) == 0)) {
        return uVar1;
      }
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return 0xffffffff;
}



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



