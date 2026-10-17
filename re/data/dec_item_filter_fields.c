// ==== _GetReqLevelString @ 100342b50 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ItemProtoDisplayImpl::_GetReqLevelString(Item&, ItemPrototype const&, std::string&) */

void __thiscall
ItemProtoDisplayImpl::_GetReqLevelString
          (ItemProtoDisplayImpl *this,Item *param_1,ItemPrototype *param_2,string *param_3)

{
  undefined8 ****ppppuVar1;
  int iVar2;
  long lVar3;
  char *pcVar4;
  uint uVar5;
  undefined8 ***local_170;
  undefined8 uStack_168;
  long local_160;
  void *local_158;
  undefined8 uStack_150;
  long local_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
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
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar5 = *(uint *)(param_2 + 0x40);
  if (uVar5 == 0) {
    iVar2 = Item::CanEquip(param_1);
    if (iVar2 == 0) goto LAB_100342cf8;
    uVar5 = 1;
  }
  uStack_58 = 0;
  local_60 = 0;
  uStack_48 = 0;
  uStack_50 = 0;
  uStack_78 = 0;
  local_80 = 0;
  uStack_68 = 0;
  uStack_70 = 0;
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
  uStack_118 = 0;
  local_120 = 0;
  uStack_108 = 0;
  uStack_110 = 0;
  uStack_138 = 0;
  local_140 = 0;
  uStack_128 = 0;
  uStack_130 = 0;
  local_158 = (void *)0x0;
  uStack_150 = 0;
  local_148 = 0;
  local_170 = (undefined8 ****)0x0;
  uStack_168 = 0;
  local_160 = 0;
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (*(uint *)(*(long *)(lVar3 + 0x18) + 0xc) < uVar5) {
    CStringManager::GetString(0x123);
    std::string::assign((char *)&local_158);
    std::string::append((char *)&local_158);
    GetHtmlString(&local_158,&local_170,1,ram0x000100fef810);
    ppppuVar1 = (undefined8 ****)local_170;
    if (-1 < local_160) {
      ppppuVar1 = &local_170;
    }
    std::string::append((char *)param_3,(ulong)ppppuVar1);
    pcVar4 = (char *)CStringManager::GetString(0x124);
    _sprintf((char *)&local_140,pcVar4);
    std::string::assign((char *)&local_158);
    GetHtmlString(&local_158,&local_170,1,ram0x000100fef7e0);
  }
  else {
    pcVar4 = (char *)CStringManager::GetString(0x122);
    _sprintf((char *)&local_140,pcVar4);
    std::string::assign((char *)&local_158);
    GetHtmlString(&local_158,&local_170,1,ram0x000100fef810);
  }
  ppppuVar1 = (undefined8 ****)local_170;
  if (-1 < local_160) {
    ppppuVar1 = &local_170;
  }
  std::string::append((char *)param_3,(ulong)ppppuVar1);
  if (local_160 < 0) {
    operator_delete(local_170);
  }
  if (local_148 < 0) {
    operator_delete(local_158);
  }
LAB_100342cf8:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_38) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== _GetAllowableClassString @ 100342d80 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ItemProtoDisplayImpl::_GetAllowableClassString(Item&, ItemPrototype const&, std::string&) */

void __thiscall
ItemProtoDisplayImpl::_GetAllowableClassString
          (ItemProtoDisplayImpl *this,Item *param_1,ItemPrototype *param_2,string *param_3)

{
  ulong uVar1;
  ulong uVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined8 ***pppuVar7;
  undefined *puVar8;
  long lVar9;
  char *pcVar10;
  size_t sVar11;
  undefined1 **ppuVar12;
  uint uVar13;
  undefined1 *local_90;
  ulong local_88;
  undefined8 local_80;
  undefined8 **local_78;
  undefined8 uStack_70;
  long local_68;
  
  puVar8 = PTR_s_instance_100f7dbe0;
  ppuVar12 = &local_90;
  uVar4 = *(uint *)(param_2 + 0x34);
  if (uVar4 != 0) {
    local_78 = (undefined8 ***)0x0;
    uStack_70 = 0;
    local_68 = 0;
    lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    uVar5 = *(uint *)(*(long *)(lVar9 + 0x18) + 0x84);
    lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)puVar8);
    uVar6 = *(uint *)(*(long *)(lVar9 + 0x18) + 0x84);
    pcVar10 = (char *)CStringManager::GetString(0x35);
    sVar11 = _strlen(pcVar10);
    if (0x7ffffffffffffff6 < sVar11) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar11 < 0x17) {
      local_80 = CONCAT17((char)sVar11,(undefined7)local_80);
    }
    else {
      uVar1 = (sVar11 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      ppuVar12 = operator_new(uVar2);
      local_80 = uVar2 | 0x8000000000000000;
      local_90 = (undefined1 *)ppuVar12;
      local_88 = sVar11;
    }
    _memmove(ppuVar12,pcVar10,sVar11);
    *(undefined1 *)((long)ppuVar12 + sVar11) = 0;
    GetHtmlString(&local_90,&local_78,1,ram0x000100fef810);
    if ((long)local_80 < 0) {
      operator_delete(local_90);
    }
    pppuVar7 = (undefined8 ***)local_78;
    if (-1 < local_68) {
      pppuVar7 = &local_78;
    }
    std::string::append((char *)param_3,(ulong)pppuVar7);
    local_90 = (undefined1 *)0x0;
    local_88 = 0;
    local_80 = 0;
    std::string::assign((char *)&local_90);
    uVar13 = *(uint *)(param_2 + 0x34);
    if ((uVar13 >> 1 & 1) != 0) {
      CStringManager::GetString(0x2e);
      std::string::append((char *)&local_90);
      uVar13 = *(uint *)(param_2 + 0x34);
    }
    if ((uVar13 >> 2 & 1) != 0) {
      uVar1 = local_88;
      if (-1 < (long)local_80) {
        uVar1 = local_80 >> 0x38;
      }
      if (uVar1 != 0) {
        std::string::append((char *)&local_90);
      }
      CStringManager::GetString(0x2f);
      std::string::append((char *)&local_90);
      uVar13 = *(uint *)(param_2 + 0x34);
    }
    if ((uVar13 >> 3 & 1) != 0) {
      uVar1 = local_88;
      if (-1 < (long)local_80) {
        uVar1 = local_80 >> 0x38;
      }
      if (uVar1 != 0) {
        std::string::append((char *)&local_90);
      }
      CStringManager::GetString(0x32);
      std::string::append((char *)&local_90);
      uVar13 = *(uint *)(param_2 + 0x34);
    }
    if ((uVar13 >> 4 & 1) != 0) {
      uVar1 = local_88;
      if (-1 < (long)local_80) {
        uVar1 = local_80 >> 0x38;
      }
      if (uVar1 != 0) {
        std::string::append((char *)&local_90);
      }
      CStringManager::GetString(0x33);
      std::string::append((char *)&local_90);
    }
    puVar3 = &DAT_100fef81c;
    if ((1 << (ulong)(uVar5 & 0x1f) & uVar4) != 1 << (ulong)(uVar6 & 0x1f)) {
      puVar3 = (undefined4 *)((long)&DAT_100fef7df + 1);
    }
    GetHtmlString(&local_90,&local_78,1,*puVar3);
    pppuVar7 = (undefined8 ***)local_78;
    if (-1 < local_68) {
      pppuVar7 = &local_78;
    }
    std::string::append((char *)param_3,(ulong)pppuVar7);
    if ((long)local_80 < 0) {
      operator_delete(local_90);
    }
    if (local_68 < 0) {
      operator_delete(local_78);
    }
  }
  return;
}



// ==== _InitData @ 1003579ec ====

/* WARNING: Removing unreachable block (ram,0x000100357a80) */
/* MenuUI::CBidQualityData::_InitData() */

void __thiscall MenuUI::CBidQualityData::_InitData(CBidQualityData *this)

{
  undefined8 *puVar1;
  CBidQualityData *pCVar2;
  long lVar3;
  void *local_58;
  undefined8 uStack_50;
  long local_48;
  undefined4 local_40;
  uint uStack_3c;
  undefined4 local_38;
  
  pCVar2 = this + 8;
  for (lVar3 = *(long *)(this + 0x10); *(long *)pCVar2 != lVar3; lVar3 = lVar3 + -0x28) {
  }
  *(long *)(this + 0x10) = *(long *)pCVar2;
  local_58 = (void *)0x0;
  uStack_50 = 0;
  local_48 = 0;
  uStack_3c = CONCAT31(uStack_3c._1_3_,1);
  CStringManager::GetString(0x377);
  std::string::assign((char *)&local_58);
  local_38 = 0xffffffff;
  puVar1 = *(undefined8 **)(this + 0x10);
  if (puVar1 < *(undefined8 **)(this + 0x18)) {
    if (local_48 < 0) {
      FUN_10000f614(puVar1,local_58,uStack_50);
    }
    else {
      puVar1[2] = local_48;
      puVar1[1] = uStack_50;
      *puVar1 = local_58;
    }
    *(undefined4 *)(puVar1 + 4) = local_38;
    puVar1[3] = CONCAT44(uStack_3c,local_40);
    puVar1 = puVar1 + 5;
    *(undefined8 **)(this + 0x10) = puVar1;
  }
  else {
    puVar1 = (undefined8 *)FUN_10035d5b8(pCVar2,&local_58);
  }
  *(undefined8 **)(this + 0x10) = puVar1;
  CStringManager::GetString(0x378);
  std::string::assign((char *)&local_58);
  local_38 = 1;
  uStack_3c = uStack_3c & 0xffffff00;
  local_40 = DAT_100fefe94;
  puVar1 = *(undefined8 **)(this + 0x10);
  if (puVar1 < *(undefined8 **)(this + 0x18)) {
    if (local_48 < 0) {
      FUN_10000f614(puVar1,local_58,uStack_50);
    }
    else {
      puVar1[2] = local_48;
      puVar1[1] = uStack_50;
      *puVar1 = local_58;
    }
    *(undefined4 *)(puVar1 + 4) = local_38;
    puVar1[3] = CONCAT44(uStack_3c,local_40);
    puVar1 = puVar1 + 5;
    *(undefined8 **)(this + 0x10) = puVar1;
  }
  else {
    puVar1 = (undefined8 *)FUN_10035d5b8(pCVar2,&local_58);
  }
  *(undefined8 **)(this + 0x10) = puVar1;
  CStringManager::GetString(0x379);
  std::string::assign((char *)&local_58);
  local_38 = 2;
  uStack_3c = uStack_3c & 0xffffff00;
  local_40 = DAT_100fefe98;
  puVar1 = *(undefined8 **)(this + 0x10);
  if (puVar1 < *(undefined8 **)(this + 0x18)) {
    if (local_48 < 0) {
      FUN_10000f614(puVar1,local_58,uStack_50);
    }
    else {
      puVar1[2] = local_48;
      puVar1[1] = uStack_50;
      *puVar1 = local_58;
    }
    *(undefined4 *)(puVar1 + 4) = local_38;
    puVar1[3] = CONCAT44(uStack_3c,local_40);
    puVar1 = puVar1 + 5;
    *(undefined8 **)(this + 0x10) = puVar1;
  }
  else {
    puVar1 = (undefined8 *)FUN_10035d5b8(pCVar2,&local_58);
  }
  *(undefined8 **)(this + 0x10) = puVar1;
  CStringManager::GetString(0x37a);
  std::string::assign((char *)&local_58);
  local_38 = 3;
  uStack_3c = uStack_3c & 0xffffff00;
  local_40 = DAT_100fefe9c;
  puVar1 = *(undefined8 **)(this + 0x10);
  if (puVar1 < *(undefined8 **)(this + 0x18)) {
    if (local_48 < 0) {
      FUN_10000f614(puVar1,local_58,uStack_50);
    }
    else {
      puVar1[2] = local_48;
      puVar1[1] = uStack_50;
      *puVar1 = local_58;
    }
    *(undefined4 *)(puVar1 + 4) = local_38;
    puVar1[3] = CONCAT44(uStack_3c,local_40);
    puVar1 = puVar1 + 5;
    *(undefined8 **)(this + 0x10) = puVar1;
  }
  else {
    puVar1 = (undefined8 *)FUN_10035d5b8(pCVar2,&local_58);
  }
  *(undefined8 **)(this + 0x10) = puVar1;
  CStringManager::GetString(0x37b);
  std::string::assign((char *)&local_58);
  local_38 = 4;
  uStack_3c = uStack_3c & 0xffffff00;
  local_40 = DAT_100fefea0;
  puVar1 = *(undefined8 **)(this + 0x10);
  if (puVar1 < *(undefined8 **)(this + 0x18)) {
    if (local_48 < 0) {
      FUN_10000f614(puVar1,local_58,uStack_50);
    }
    else {
      puVar1[2] = local_48;
      puVar1[1] = uStack_50;
      *puVar1 = local_58;
    }
    *(undefined4 *)(puVar1 + 4) = local_38;
    puVar1[3] = CONCAT44(uStack_3c,local_40);
    puVar1 = puVar1 + 5;
    *(undefined8 **)(this + 0x10) = puVar1;
  }
  else {
    puVar1 = (undefined8 *)FUN_10035d5b8(pCVar2,&local_58);
  }
  *(undefined8 **)(this + 0x10) = puVar1;
  CStringManager::GetString(0x37c);
  std::string::assign((char *)&local_58);
  local_38 = 5;
  uStack_3c = uStack_3c & 0xffffff00;
  local_40 = DAT_100fefea4;
  puVar1 = *(undefined8 **)(this + 0x10);
  if (puVar1 < *(undefined8 **)(this + 0x18)) {
    if (local_48 < 0) {
      FUN_10000f614(puVar1,local_58,uStack_50);
    }
    else {
      puVar1[2] = local_48;
      puVar1[1] = uStack_50;
      *puVar1 = local_58;
    }
    *(undefined4 *)(puVar1 + 4) = local_38;
    puVar1[3] = CONCAT44(uStack_3c,local_40);
    puVar1 = puVar1 + 5;
    *(undefined8 **)(this + 0x10) = puVar1;
  }
  else {
    puVar1 = (undefined8 *)FUN_10035d5b8(pCVar2,&local_58);
  }
  *(undefined8 **)(this + 0x10) = puVar1;
  CStringManager::GetString(0x37d);
  std::string::assign((char *)&local_58);
  local_38 = 6;
  uStack_3c = uStack_3c & 0xffffff00;
  local_40 = DAT_100fefea8;
  puVar1 = *(undefined8 **)(this + 0x10);
  if (puVar1 < *(undefined8 **)(this + 0x18)) {
    if (local_48 < 0) {
      FUN_10000f614(puVar1,local_58,uStack_50);
    }
    else {
      puVar1[2] = local_48;
      puVar1[1] = uStack_50;
      *puVar1 = local_58;
    }
    *(undefined4 *)(puVar1 + 4) = local_38;
    puVar1[3] = CONCAT44(uStack_3c,local_40);
    puVar1 = puVar1 + 5;
    *(undefined8 **)(this + 0x10) = puVar1;
  }
  else {
    puVar1 = (undefined8 *)FUN_10035d5b8(pCVar2,&local_58);
  }
  *(undefined8 **)(this + 0x10) = puVar1;
  if (local_48 < 0) {
    operator_delete(local_58);
  }
  return;
}



// ==== GetData @ 100357f68 ====

/* MenuUI::CBidQualityData::GetData(int) */

long __thiscall MenuUI::CBidQualityData::GetData(CBidQualityData *this,int param_1)

{
  long lVar1;
  
  if (-1 < param_1) {
    lVar1 = 0;
    if (param_1 < (int)((ulong)(*(long *)(this + 0x10) - *(long *)(this + 8)) >> 3) * -0x33333333) {
      lVar1 = *(long *)(this + 8) + (ulong)(uint)param_1 * 0x28;
    }
    return lVar1;
  }
  return 0;
}



// ==== GetQualityColor @ 10017e3e8 ====

/* GetQualityColor(unsigned int) */

undefined * GetQualityColor(uint param_1)

{
  uint uVar1;
  
  uVar1 = 2;
  if (param_1 < 8) {
    uVar1 = param_1;
  }
  return &DAT_100fe3590 + (ulong)uVar1 * 4;
}



// ==== _GetReqLevelString @ 100342b50 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ItemProtoDisplayImpl::_GetReqLevelString(Item&, ItemPrototype const&, std::string&) */

void __thiscall
ItemProtoDisplayImpl::_GetReqLevelString
          (ItemProtoDisplayImpl *this,Item *param_1,ItemPrototype *param_2,string *param_3)

{
  undefined8 ****ppppuVar1;
  int iVar2;
  long lVar3;
  char *pcVar4;
  uint uVar5;
  undefined8 ***local_170;
  undefined8 uStack_168;
  long local_160;
  void *local_158;
  undefined8 uStack_150;
  long local_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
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
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar5 = *(uint *)(param_2 + 0x40);
  if (uVar5 == 0) {
    iVar2 = Item::CanEquip(param_1);
    if (iVar2 == 0) goto LAB_100342cf8;
    uVar5 = 1;
  }
  uStack_58 = 0;
  local_60 = 0;
  uStack_48 = 0;
  uStack_50 = 0;
  uStack_78 = 0;
  local_80 = 0;
  uStack_68 = 0;
  uStack_70 = 0;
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
  uStack_118 = 0;
  local_120 = 0;
  uStack_108 = 0;
  uStack_110 = 0;
  uStack_138 = 0;
  local_140 = 0;
  uStack_128 = 0;
  uStack_130 = 0;
  local_158 = (void *)0x0;
  uStack_150 = 0;
  local_148 = 0;
  local_170 = (undefined8 ****)0x0;
  uStack_168 = 0;
  local_160 = 0;
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (*(uint *)(*(long *)(lVar3 + 0x18) + 0xc) < uVar5) {
    CStringManager::GetString(0x123);
    std::string::assign((char *)&local_158);
    std::string::append((char *)&local_158);
    GetHtmlString(&local_158,&local_170,1,ram0x000100fef810);
    ppppuVar1 = (undefined8 ****)local_170;
    if (-1 < local_160) {
      ppppuVar1 = &local_170;
    }
    std::string::append((char *)param_3,(ulong)ppppuVar1);
    pcVar4 = (char *)CStringManager::GetString(0x124);
    _sprintf((char *)&local_140,pcVar4);
    std::string::assign((char *)&local_158);
    GetHtmlString(&local_158,&local_170,1,ram0x000100fef7e0);
  }
  else {
    pcVar4 = (char *)CStringManager::GetString(0x122);
    _sprintf((char *)&local_140,pcVar4);
    std::string::assign((char *)&local_158);
    GetHtmlString(&local_158,&local_170,1,ram0x000100fef810);
  }
  ppppuVar1 = (undefined8 ****)local_170;
  if (-1 < local_160) {
    ppppuVar1 = &local_170;
  }
  std::string::append((char *)param_3,(ulong)ppppuVar1);
  if (local_160 < 0) {
    operator_delete(local_170);
  }
  if (local_148 < 0) {
    operator_delete(local_158);
  }
LAB_100342cf8:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_38) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



