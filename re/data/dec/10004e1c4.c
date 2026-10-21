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
