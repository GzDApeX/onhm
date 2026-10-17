// ==== HandleEquipRespon @ 10004e77c ====

/* CGameSession::HandleEquipRespon(INetPacket&) */

void __thiscall CGameSession::HandleEquipRespon(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  char *pcVar3;
  long *plVar4;
  Hero *this_00;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    if (*(long *)(this + 0x5c0) == 0) goto LAB_10004e838;
    iVar2 = 0;
LAB_10004e7ac:
    pcVar3 = (char *)GetErrorMessage(iVar2);
  }
  else {
    iVar2 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    this_00 = *(Hero **)(this + 0x5c0);
    if ((this_00 != (Hero *)0x0) && (iVar2 == 0x6000)) {
      Hero::LoadFromCharacterStatsPacket(this_00,param_1);
      plVar4 = *(long **)(this + 0x5c0);
      (**(code **)(*plVar4 + 0x368))(plVar4,plVar4[0x1122],0xffffffff,0,1);
      goto LAB_10004e838;
    }
    if (this_00 == (Hero *)0x0 || iVar2 != 0x6025) {
      if ((this_00 == (Hero *)0x0) || (iVar2 != 0x6026)) {
        if (this_00 == (Hero *)0x0) goto LAB_10004e838;
        goto LAB_10004e7ac;
      }
      iVar2 = 0x80c;
    }
    else {
      iVar2 = 0x20c9;
    }
    pcVar3 = (char *)CStringManager::GetString(iVar2);
  }
  Hero::ReportError(pcVar3,0);
LAB_10004e838:
  DlgCharacter::SetWaitChangeEqOver
            (*(DlgCharacter **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x310));
  return;
}



// ==== HandleItemChangeSlot @ 10004e0cc ====

/* CGameSession::HandleItemChangeSlot(INetPacket&) */

void __thiscall CGameSession::HandleItemChangeSlot(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  long lVar4;
  long *plVar5;
  INetPacket *pIVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  int unaff_w19;
  ItemStorage *this_00;
  
  uVar9 = *(ulong *)(param_1 + 0x18);
  uVar8 = uVar9 + 8;
  uVar7 = *(ulong *)(param_1 + 0x28);
  pIVar6 = param_1;
  if (uVar8 <= uVar7) {
    pIVar6 = *(INetPacket **)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar8;
    uVar9 = uVar8;
  }
  uVar1 = uVar9 + 4;
  if (uVar1 <= uVar7) {
    uVar8 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar9 + 8;
    uVar9 = uVar1;
    uVar1 = uVar2;
  }
  if (uVar1 <= uVar7) {
    unaff_w19 = *(int *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  this_00 = *(ItemStorage **)(*(long *)(this + 0x5c0) + 0x8900);
  if ((((((uint)uVar8 < 0x1d1) &&
        (lVar4 = *(long *)(this_00 + (uVar8 & 0xffffffff) * 8 + 0x70), lVar4 != 0)) &&
       (*(INetPacket **)(lVar4 + 8) == pIVar6)) ||
      (lVar4 = ItemStorage::GetItemByGuid(this_00,(ulonglong)pIVar6), lVar4 != 0)) &&
     (iVar3 = ItemStorage::SwapItem(this_00,*(int *)(lVar4 + 0x20),unaff_w19), iVar3 != 0)) {
    plVar5 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
                    /* WARNING: Could not recover jumptable at 0x00010004e1b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar5 + 0x3b8))();
    return;
  }
  return;
}



// ==== HandleItemSwapSlot @ 10004e1c4 ====

/* CGameSession::HandleItemSwapSlot(INetPacket&) */

void CGameSession::HandleItemSwapSlot(INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  ItemStorage *this;
  long *plVar3;
  long in_x1;
  long in_x8;
  ulong uVar4;
  ulong uVar5;
  long lVar6;
  ulong uVar7;
  uint unaff_w19;
  uint unaff_w20;
  Item *pIVar8;
  
  uVar7 = *(ulong *)(in_x1 + 0x18);
  uVar4 = uVar7 + 8;
  uVar5 = *(ulong *)(in_x1 + 0x28);
  if (uVar4 <= uVar5) {
    in_x8 = *(long *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar7 = uVar4;
  }
  uVar4 = uVar7 + 4;
  if (uVar4 <= uVar5) {
    unaff_w19 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar7 = uVar4;
  }
  uVar1 = uVar7 + 8;
  if (uVar1 <= uVar5) {
    uVar4 = *(ulong *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar7 = uVar1;
  }
  if (uVar7 + 4 <= uVar5) {
    unaff_w20 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar7);
    *(ulong *)(in_x1 + 0x18) = uVar7 + 4;
  }
  this = *(ItemStorage **)(*(long *)(param_1 + 0x5c0) + 0x8900);
  if (unaff_w19 < 0x1d1) {
    pIVar8 = *(Item **)(this + (ulong)unaff_w19 * 8 + 0x70);
  }
  else {
    pIVar8 = (Item *)0x0;
  }
  if (unaff_w20 < 0x1d1) {
    lVar6 = *(long *)(this + (ulong)unaff_w20 * 8 + 0x70);
  }
  else {
    lVar6 = 0;
  }
  if ((((pIVar8 != (Item *)0x0) && (*(long *)(pIVar8 + 8) == in_x8)) &&
      ((lVar6 == 0 || (*(ulong *)(lVar6 + 8) == uVar4)))) &&
     (iVar2 = ItemStorage::SwapItem(this,unaff_w19,unaff_w20), iVar2 != 0)) {
    if ((unaff_w19 < 0x14) && (unaff_w20 - 0x15 < 0x78)) {
      SfxUI::PlayEquipSound(pIVar8,false);
    }
    else if ((unaff_w19 - 0x15 < 0x78) && (unaff_w20 < 0x14)) {
      SfxUI::PlayEquipSound(pIVar8,true);
    }
    else {
      SfxUI::Play2DSfx(0x26,0,0);
    }
    plVar3 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
                    /* WARNING: Could not recover jumptable at 0x00010004e354. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar3 + 0x3b8))();
    return;
  }
  return;
}



// ==== HandleEquipAppearance @ 10004e358 ====

/* CGameSession::HandleEquipAppearance(INetPacket&) */

void __thiscall CGameSession::HandleEquipAppearance(CGameSession *this,INetPacket *param_1)

{
  int iVar1;
  Hero *this_00;
  Hero *pHVar2;
  DlgCharacter *this_01;
  ulonglong uVar3;
  
  uVar3 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8;
  this_00 = (Hero *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar3);
  if ((this_00 != (Hero *)0x0) && (((**(uint **)(this_00 + 0x18) ^ 0xffffffff) & 0x20a) == 0)) {
    (**(code **)(*(long *)this_00 + 0x350))(this_00,param_1);
    if (*(long *)(this_00 + 0x80) != 0) {
      (**(code **)(*(long *)this_00 + 0x368))(this_00,*(long *)(this_00 + 0x80),0xffffffff,0,1);
    }
    pHVar2 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if (this_00 == pHVar2) {
      Hero::LoadFromCharacterStatsPacket(this_00,param_1);
      (**(code **)(*(long *)this_00 + 0x368))
                (this_00,*(undefined8 *)(this_00 + 0x8910),0xffffffff,0,1);
      if ((*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) != 0) &&
         (this_01 = *(DlgCharacter **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x310)
         , this_01 != (DlgCharacter *)0x0)) {
        DlgCharacter::SetWaitChangeEqOver(this_01);
      }
      iVar1 = TeachMgr::IsNeedCheckHint();
      if (iVar1 != 0) {
        TeachMgr::CheckHint(*(TeachMgr **)PTR_s_instance_100f7dbd8,0xe,(LocatableObject *)0x0);
      }
    }
    *(undefined4 *)(this_00 + 0xa4) = 0;
  }
  return;
}



