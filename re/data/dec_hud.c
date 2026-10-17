// ==== InitMoveInfo @ 100150e30 ====

/* Unit::InitMoveInfo(MoveInfo&) const */

void __thiscall Unit::InitMoveInfo(Unit *this,MoveInfo *param_1)

{
  long *plVar1;
  undefined4 uVar2;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  *(undefined8 *)param_1 = *(undefined8 *)(this + 8);
  ProtectedVEC3::get();
  *(undefined4 *)(param_1 + 0xc) = local_2c;
  ProtectedVEC3::get();
  *(undefined4 *)(param_1 + 0x10) = local_28;
  ProtectedVEC3::get();
  *(undefined4 *)(param_1 + 0x14) = local_24;
  uVar2 = LocatableObject::GetRotationY((LocatableObject *)this);
  *(undefined4 *)(param_1 + 0x18) = uVar2;
  uVar2 = LocatableObject::GetRotationPitch((LocatableObject *)this);
  *(undefined4 *)(param_1 + 0x1c) = uVar2;
  *(undefined4 *)(param_1 + 0x24) = 0;
  plVar1 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (plVar1 == (long *)0x0) {
    *(undefined4 *)(param_1 + 0x20) = 0xc47a0000;
    *(undefined4 *)(param_1 + 0x30) = 0;
    *(undefined8 *)(param_1 + 0x28) = 0;
    local_24 = 0;
  }
  else {
    *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)((long)plVar1 + 0x7f64);
    uVar2 = (**(code **)(*plVar1 + 0x60))();
    *(undefined4 *)(param_1 + 0x28) = uVar2;
    LocatableObject::GetSpeedDirection();
    *(undefined4 *)(param_1 + 0x2c) = local_2c;
    LocatableObject::GetSpeedDirection();
    *(undefined4 *)(param_1 + 0x30) = local_28;
    LocatableObject::GetSpeedDirection();
  }
  *(undefined4 *)(param_1 + 0x34) = local_24;
  return;
}



// ==== SetSpeed @ 100124094 ====

/* LocatableObject::SetSpeed(float) */

void __thiscall LocatableObject::SetSpeed(LocatableObject *this,float param_1)

{
  float fVar1;
  
  fVar1 = 0.0;
  if (0.0 <= param_1) {
    fVar1 = param_1;
  }
  *(float *)(this + 0x144) = fVar1;
  return;
}



// ==== HandleSpellInit @ 100069c20 ====

/* CGameSession::HandleSpellInit(INetPacket&) */

void __thiscall CGameSession::HandleSpellInit(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ushort uVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  ulong uVar6;
  long lVar7;
  ulong uVar8;
  uint uVar9;
  uint uVar10;
  ulong uVar11;
  ulong uVar12;
  ulong uVar13;
  undefined4 local_48;
  undefined1 local_44;
  undefined2 local_42;
  
  uVar11 = *(long *)(param_1 + 0x18) + 2;
  if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
    uVar2 = *(ushort *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    uVar10 = (uint)uVar2;
    *(ulong *)(param_1 + 0x18) = uVar11;
    if (uVar2 != 0) {
      uVar9 = 0;
      do {
        uVar11 = *(long *)(param_1 + 0x18) + 4;
        if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
          uVar9 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
          *(ulong *)(param_1 + 0x18) = uVar11;
        }
        Hero::AddSpell(*(Hero **)(this + 0x5c0),uVar9);
        uVar10 = uVar10 - 1;
      } while (uVar10 != 0);
    }
  }
  _LoadTalent(this,param_1);
  iVar5 = _LoadUiConfig(this,param_1);
  if (iVar5 != 0) {
    iVar5 = 0;
    uVar11 = 0;
    uVar12 = 0;
    uVar13 = 0;
    do {
      uVar6 = *(ulong *)(param_1 + 0x18);
      uVar1 = uVar6 + 4;
      uVar8 = *(ulong *)(param_1 + 0x28);
      if (uVar1 <= uVar8) {
        uVar11 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar6);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar6 = uVar1;
      }
      uVar1 = uVar6 + 1;
      if (uVar1 <= uVar8) {
        uVar12 = (ulong)*(byte *)(*(long *)(param_1 + 0x10) + uVar6);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar6 = uVar1;
      }
      if (uVar6 + 2 <= uVar8) {
        uVar13 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar6);
        *(ulong *)(param_1 + 0x18) = uVar6 + 2;
      }
      Hero::AddSpellToSlot(*(Hero **)(this + 0x5c0),iVar5,uVar13 << 0x30 | uVar12 << 0x20 | uVar11);
      iVar5 = iVar5 + 1;
    } while (iVar5 != 6);
    uVar10 = 0;
    local_48 = 0;
    local_44 = 0;
    local_42 = 0;
    do {
      uVar12 = *(ulong *)(param_1 + 0x18);
      uVar11 = uVar12 + 4;
      uVar13 = *(ulong *)(param_1 + 0x28);
      if (uVar11 <= uVar13) {
        local_48 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar12);
        *(ulong *)(param_1 + 0x18) = uVar11;
        uVar12 = uVar11;
      }
      uVar11 = uVar12 + 1;
      if (uVar11 <= uVar13) {
        local_44 = *(undefined1 *)(*(long *)(param_1 + 0x10) + uVar12);
        *(ulong *)(param_1 + 0x18) = uVar11;
        uVar12 = uVar11;
      }
      if (uVar12 + 2 <= uVar13) {
        local_42 = *(undefined2 *)(*(long *)(param_1 + 0x10) + uVar12);
        *(ulong *)(param_1 + 0x18) = uVar12 + 2;
      }
      Hero::AddShortcutToSlot(*(Hero **)(this + 0x5c0),uVar10,(ActionBarSlot *)&local_48);
      uVar10 = uVar10 + 1;
    } while (uVar10 != 0x24);
    Hero::LoadSpellProto(*(Hero **)(this + 0x5c0),0);
    puVar3 = PTR_s_instance_100f7db78;
    lVar7 = *(long *)PTR_s_instance_100f7db78;
    if ((lVar7 != 0) && (*(char *)(lVar7 + 0x7fc) == '\x01')) {
      ButtonSwitch::RefreshSpell(*(ButtonSwitch **)(lVar7 + 600));
      DlgBusinessSkills::RefreshBusinessSkill(*(DlgBusinessSkills **)(*(long *)puVar3 + 0x4a8));
      puVar4 = PTR_s_instance_100f7dbe0;
      lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      if ((lVar7 != 0) &&
         (lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4), lVar7 == *(long *)(this + 0x5c0))) {
        DlgTalent::UpdateItem(*(DlgTalent **)(*(long *)puVar3 + 0x3b0));
        DlgSpellTalent::UpdateItem(*(DlgSpellTalent **)(*(long *)puVar3 + 0x3a8));
        DlgShortcutBar::UpdateItem(*(DlgShortcutBar **)(*(long *)puVar3 + 0x2a0));
      }
    }
  }
  return;
}



// ==== HandleActionSlotUpdate @ 10006d6c0 ====

/* CGameSession::HandleActionSlotUpdate(INetPacket&) */

void __thiscall CGameSession::HandleActionSlotUpdate(CGameSession *this,INetPacket *param_1)

{
  byte bVar1;
  ushort uVar2;
  undefined4 uVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  ulong uVar8;
  
  uVar6 = *(ulong *)(param_1 + 0x18);
  uVar4 = uVar6 + 4;
  uVar5 = *(ulong *)(param_1 + 0x28);
  if (uVar5 < uVar4) {
    uVar3 = 0;
  }
  else {
    uVar3 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar7 = uVar6 + 8;
    uVar6 = uVar4;
    uVar4 = uVar7;
  }
  if (uVar5 < uVar4) {
    uVar7 = 0;
  }
  else {
    uVar7 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar6 = uVar4;
  }
  uVar4 = uVar6 + 1;
  if (uVar5 < uVar4) {
    uVar8 = 0;
    uVar4 = uVar6;
  }
  else {
    bVar1 = *(byte *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar8 = (ulong)bVar1 << 0x20;
  }
  if (uVar5 < uVar4 + 2) {
    uVar4 = 0;
  }
  else {
    uVar2 = *(ushort *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar4 + 2;
    uVar4 = (ulong)uVar2 << 0x30;
  }
  Hero::AddSpellToSlot(*(Hero **)(this + 0x5c0),uVar3,uVar8 | uVar7 | uVar4);
  if (((*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) != 0) &&
      (*(char *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x7fc) == '\x01')) &&
     (*(ButtonSwitch **)(*(long *)PTR_s_instance_100f7db78 + 600) != (ButtonSwitch *)0x0)) {
    ButtonSwitch::RefreshSpell(*(ButtonSwitch **)(*(long *)PTR_s_instance_100f7db78 + 600));
    return;
  }
  return;
}



// ==== HandlePlayerAttributeRespon @ 100020814 ====

/* CGameSession::HandlePlayerAttributeRespon(INetPacket&) */

void __thiscall CGameSession::HandlePlayerAttributeRespon(CGameSession *this,INetPacket *param_1)

{
  undefined *puVar1;
  int iVar2;
  DlgCharacter *this_00;
  
  if (*(Hero **)(this + 0x5c0) != (Hero *)0x0) {
    Hero::LoadFromCharacterStatsPacket(*(Hero **)(this + 0x5c0),param_1);
    puVar1 = PTR_s_instance_100f7db78;
    if (*(DlgCharacter **)(*(long *)PTR_s_instance_100f7db78 + 0x310) != (DlgCharacter *)0x0) {
      DlgCharacter::UpdateCharacterAttributes
                (*(DlgCharacter **)(*(long *)PTR_s_instance_100f7db78 + 0x310));
    }
    IGM::UpdateHeroAccPropValue(*(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178));
    if (((*(long *)puVar1 != 0) &&
        (this_00 = *(DlgCharacter **)(*(long *)puVar1 + 0x310), this_00 != (DlgCharacter *)0x0)) &&
       (iVar2 = DlgCharacter::IsPropertyShow(this_00), iVar2 != 0)) {
      DlgCharacter::SetCurAttr(this_00);
      return;
    }
  }
  return;
}



