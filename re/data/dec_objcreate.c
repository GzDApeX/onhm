// ==== HandleObjectCreate @ 100024140 ====

/* CGameSession::HandleObjectCreate(INetPacket&) */

void __thiscall CGameSession::HandleObjectCreate(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  int iVar3;
  Item *this_00;
  char *pcVar4;
  uint uVar5;
  ulonglong uVar6;
  ItemStorage *this_01;
  
  uVar1 = *(long *)(param_1 + 0x18) + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    uVar6 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    puVar2 = PTR_s_instance_100f7daa0;
    uVar5 = (uint)(uVar6 >> 0x20);
    if (((uVar5 ^ 0xffffffff) & 0x12) == 0) {
      ObjectServer::SpawnStaticObject(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar6,param_1);
    }
    else if (((uVar5 ^ 0xffffffff) & 10) == 0) {
      ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar6);
      ObjectServer::SpawnUnit(*(ObjectServer **)puVar2,uVar6,param_1);
    }
    else if (uVar5 == 0x802) {
      ObjectServer::SpawnEtherealObject(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar6,param_1);
    }
    else if (uVar5 == 4) {
      this_01 = *(ItemStorage **)(*(long *)(this + 0x5c0) + 0x8900);
      this_00 = (Item *)ItemStorage::CreateItemByPacket(this_01,param_1);
      if (this_00 != (Item *)0x0) {
        *(ulonglong *)(this_00 + 8) = uVar6;
        ItemStorage::AddItemToSlot(this_01,this_00,*(int *)(this_00 + 0x20));
        (**(code **)(**(long **)(this + 0x5c0) + 0x3b8))();
        iVar3 = Item::IsMountSummon(this_00);
        puVar2 = PTR_s_instance_100f7dbd8;
        if (iVar3 != 0) {
          TeachMgr::CheckHint(*(TeachMgr **)PTR_s_instance_100f7dbd8,0x29,(LocatableObject *)0x0);
        }
        iVar3 = Item::IsResgents(this_00);
        if (iVar3 != 0) {
          TeachMgr::CheckHint(*(TeachMgr **)puVar2,0x38,(LocatableObject *)0x0);
        }
      }
    }
    if (*(ulonglong *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88) != uVar6) {
      return;
    }
  }
  OnHeroCreated(this);
  pcVar4 = *(char **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58);
  if (pcVar4 == (char *)0x0) {
    return;
  }
  GS_GamePlay::CompleteDelayedAuthorityRelocation(pcVar4);
  return;
}



// ==== LoadFromCreatePacket @ 10010b018 ====

/* Hero::LoadFromCreatePacket(INetPacket&) */

void __thiscall Hero::LoadFromCreatePacket(Hero *this,INetPacket *param_1)

{
  QuestLog *pQVar1;
  ulong uVar2;
  void *pvVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  long lVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  
  Player::LoadFromCreatePacket((Player *)this,param_1);
  CharacterAttribute::read((CharacterAttribute *)(this + 0x8508),param_1);
  uVar4 = *(ulong *)(param_1 + 0x18);
  uVar2 = uVar4 + 4;
  uVar5 = *(ulong *)(param_1 + 0x28);
  if (uVar2 <= uVar5) {
    iVar10 = *(int *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar4 = uVar2;
    if (iVar10 != 0) {
      do {
        uVar4 = *(ulong *)(param_1 + 0x18);
        uVar2 = uVar4 + 4;
        uVar5 = *(ulong *)(param_1 + 0x28);
        if (uVar5 < uVar2) {
          uVar8 = 0;
          uVar6 = uVar2;
          if (uVar5 < uVar2) goto LAB_10010b0e0;
LAB_10010b0b4:
          uVar9 = *(uint *)(*(long *)(param_1 + 0x10) + uVar4);
          *(ulong *)(param_1 + 0x18) = uVar6;
        }
        else {
          uVar8 = *(uint *)(*(long *)(param_1 + 0x10) + uVar4);
          *(ulong *)(param_1 + 0x18) = uVar2;
          uVar6 = uVar4 + 8;
          uVar4 = uVar2;
          if (uVar6 <= uVar5) goto LAB_10010b0b4;
LAB_10010b0e0:
          uVar9 = 0;
        }
        pQVar1 = (QuestLog *)GetQuestLogByEntry(this,uVar8);
        if (pQVar1 == (QuestLog *)0x0) {
          pQVar1 = operator_new(0x3c0);
          QuestLog::QuestLog(pQVar1);
          uVar2 = QuestLog::Init(pQVar1,param_1,this,uVar8,uVar9);
          if ((uVar2 & 1) == 0) {
            pvVar3 = (void *)QuestLog::~QuestLog(pQVar1);
            operator_delete(pvVar3);
          }
        }
        else {
          QuestLog::Init(pQVar1,param_1,this,uVar8,uVar9);
        }
        iVar10 = iVar10 + -1;
      } while (iVar10 != 0);
      uVar5 = *(ulong *)(param_1 + 0x28);
      uVar4 = *(ulong *)(param_1 + 0x18);
    }
  }
  if (uVar4 + 4 <= uVar5) {
    *(undefined4 *)(this + 0x89e0) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar4);
    uVar4 = *(long *)(param_1 + 0x18) + 4;
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
  }
  uVar2 = uVar4 + 1;
  if (uVar5 < uVar2) {
    if (uVar2 <= uVar5) goto LAB_10010b218;
LAB_10010b17c:
    if (uVar2 <= uVar5) goto LAB_10010b240;
LAB_10010b184:
    if (uVar2 <= uVar5) goto LAB_10010b268;
LAB_10010b18c:
    if (uVar2 <= uVar5) goto LAB_10010b290;
LAB_10010b194:
    if (uVar2 <= uVar5) goto LAB_10010b2b8;
LAB_10010b19c:
    if (uVar2 <= uVar5) goto LAB_10010b2e0;
LAB_10010b1a4:
    if (uVar5 < uVar2) goto LAB_10010b1c4;
  }
  else {
    this[0x89f0] = *(Hero *)(*(long *)(param_1 + 0x10) + uVar4);
    lVar7 = *(long *)(param_1 + 0x18);
    uVar4 = lVar7 + 1;
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar2 = lVar7 + 2;
    if (uVar5 < uVar2) goto LAB_10010b17c;
LAB_10010b218:
    this[0x89f1] = *(Hero *)(*(long *)(param_1 + 0x10) + uVar4);
    lVar7 = *(long *)(param_1 + 0x18);
    uVar4 = lVar7 + 1;
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar2 = lVar7 + 2;
    if (uVar5 < uVar2) goto LAB_10010b184;
LAB_10010b240:
    this[0x89f2] = *(Hero *)(*(long *)(param_1 + 0x10) + uVar4);
    lVar7 = *(long *)(param_1 + 0x18);
    uVar4 = lVar7 + 1;
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar2 = lVar7 + 2;
    if (uVar5 < uVar2) goto LAB_10010b18c;
LAB_10010b268:
    this[0x89f3] = *(Hero *)(*(long *)(param_1 + 0x10) + uVar4);
    lVar7 = *(long *)(param_1 + 0x18);
    uVar4 = lVar7 + 1;
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar2 = lVar7 + 2;
    if (uVar5 < uVar2) goto LAB_10010b194;
LAB_10010b290:
    this[0x89f4] = *(Hero *)(*(long *)(param_1 + 0x10) + uVar4);
    lVar7 = *(long *)(param_1 + 0x18);
    uVar4 = lVar7 + 1;
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar2 = lVar7 + 2;
    if (uVar5 < uVar2) goto LAB_10010b19c;
LAB_10010b2b8:
    this[0x89f5] = *(Hero *)(*(long *)(param_1 + 0x10) + uVar4);
    lVar7 = *(long *)(param_1 + 0x18);
    uVar4 = lVar7 + 1;
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar2 = lVar7 + 2;
    if (uVar5 < uVar2) goto LAB_10010b1a4;
LAB_10010b2e0:
    this[0x89f6] = *(Hero *)(*(long *)(param_1 + 0x10) + uVar4);
    lVar7 = *(long *)(param_1 + 0x18);
    uVar4 = lVar7 + 1;
    *(ulong *)(param_1 + 0x18) = uVar4;
    if (*(ulong *)(param_1 + 0x28) < lVar7 + 2U) goto LAB_10010b1c4;
  }
  this[0x89f7] = *(Hero *)(*(long *)(param_1 + 0x10) + uVar4);
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 1;
LAB_10010b1c4:
  Unit::InitMoveInfo((Unit *)this,(MoveInfo *)(this + 0x7f28));
  this[0x7ed0] = (Hero)0x1;
  return;
}



// ==== LoadFromCreatePacket @ 100132990 ====

/* Player::LoadFromCreatePacket(INetPacket&) */

void __thiscall Player::LoadFromCreatePacket(Player *this,INetPacket *param_1)

{
  Player PVar1;
  void *pvVar2;
  undefined4 uVar3;
  long lVar4;
  uint uVar5;
  int extraout_w10;
  int iVar6;
  ulong uVar7;
  ulong uVar8;
  
  Unit::LoadFromCreatePacket((Unit *)this,param_1);
  uVar7 = *(long *)(param_1 + 0x18) + 2;
  if (*(ulong *)(param_1 + 0x28) < uVar7) {
    uVar5 = 0;
    PVar1 = this[0x1ef];
  }
  else {
    uVar5 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar7;
    PVar1 = this[0x1ef];
  }
  if ((char)PVar1 < '\0') {
    **(undefined1 **)(this + 0x1d8) = 0;
    *(undefined8 *)(this + 0x1e0) = 0;
  }
  else {
    this[0x1d8] = (Player)0x0;
    this[0x1ef] = (Player)0x0;
  }
  lVar4 = *(long *)(param_1 + 0x18);
  uVar7 = *(ulong *)(param_1 + 0x28);
  if ((uVar5 != 0) && (uVar8 = (ulong)uVar5, uVar8 <= uVar7 - lVar4)) {
    if ((char)this[0x1ef] < '\0') {
      **(undefined1 **)(this + 0x1d8) = 0;
      *(undefined8 *)(this + 0x1e0) = 0;
    }
    else {
      this[0x1d8] = (Player)0x0;
      this[0x1ef] = (Player)0x0;
    }
    pvVar2 = operator_new__(uVar8);
    uVar7 = *(long *)(param_1 + 0x18) + uVar8;
    if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar8);
      *(ulong *)(param_1 + 0x18) = uVar7;
    }
    std::string::append((char *)(this + 0x1d8),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar4 = *(long *)(param_1 + 0x18);
    uVar7 = *(ulong *)(param_1 + 0x28);
  }
  if (uVar7 < lVar4 + 2U) {
    uVar5 = 0;
    PVar1 = this[0xff];
  }
  else {
    uVar5 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + lVar4);
    *(ulong *)(param_1 + 0x18) = lVar4 + 2U;
    PVar1 = this[0xff];
  }
  if ((char)PVar1 < '\0') {
    **(undefined1 **)(this + 0xe8) = 0;
    *(undefined8 *)(this + 0xf0) = 0;
  }
  else {
    this[0xe8] = (Player)0x0;
    this[0xff] = (Player)0x0;
  }
  lVar4 = *(long *)(param_1 + 0x18);
  uVar7 = *(ulong *)(param_1 + 0x28);
  if ((uVar5 != 0) && (uVar8 = (ulong)uVar5, uVar8 <= uVar7 - lVar4)) {
    if ((char)this[0xff] < '\0') {
      **(undefined1 **)(this + 0xe8) = 0;
      *(undefined8 *)(this + 0xf0) = 0;
    }
    else {
      this[0xe8] = (Player)0x0;
      this[0xff] = (Player)0x0;
    }
    pvVar2 = operator_new__(uVar8);
    uVar7 = *(long *)(param_1 + 0x18) + uVar8;
    if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar8);
      *(ulong *)(param_1 + 0x18) = uVar7;
    }
    std::string::append((char *)(this + 0xe8),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar4 = *(long *)(param_1 + 0x18);
    uVar7 = *(ulong *)(param_1 + 0x28);
  }
  if (lVar4 + 4U <= uVar7) {
    *(undefined4 *)(this + 0x100) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar4);
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  }
  LoadFromVipInfoPacket(this,param_1);
  uVar5 = 0x20;
  do {
    Object::SetU32Value((Object *)this,uVar5,param_1);
    uVar5 = uVar5 + 1;
  } while (uVar5 != 0x51);
  (**(code **)(*(long *)this + 0x350))(this,param_1);
  uVar7 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar7) {
    uVar3 = 0;
  }
  else {
    uVar3 = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar7;
  }
  Unit::SetStandState((Unit *)this,uVar3);
  uVar7 = *(long *)(param_1 + 0x18) + 4;
  iVar6 = extraout_w10;
  if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
    iVar6 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar7;
  }
  this[0x649] = (Player)(iVar6 == *(int *)(*(long *)(this + 0x18) + 0x18));
  return;
}



// ==== LoadFromCreatePacket @ 10014fc68 ====

/* Unit::LoadFromCreatePacket(INetPacket&) */

void __thiscall Unit::LoadFromCreatePacket(Unit *this,INetPacket *param_1)

{
  ulong uVar1;
  byte bVar2;
  long lVar3;
  long lVar4;
  undefined4 extraout_w10;
  undefined4 uVar5;
  ulong uVar6;
  uint uVar7;
  int iVar8;
  
  LocatableObject::LoadFromCreatePacket((LocatableObject *)this,param_1);
  uVar7 = 1;
  do {
    Object::SetU32Value((Object *)this,uVar7,param_1);
    uVar7 = uVar7 + 1;
  } while (uVar7 != 0x20);
  lVar3 = *(long *)(param_1 + 0x18);
  uVar1 = lVar3 + 1;
  uVar6 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar6) {
    this[0xe0] = *(Unit *)(*(long *)(param_1 + 0x10) + lVar3);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar3 = lVar4 + 1;
    *(long *)(param_1 + 0x18) = lVar3;
    uVar6 = *(ulong *)(param_1 + 0x28);
    uVar1 = lVar4 + 2;
  }
  if (uVar6 < uVar1) {
    uVar7 = 0;
  }
  else {
    uVar7 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + lVar3);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  *(uint *)(this + 0x578) = *(uint *)(this + 0x578) & 0xfffffffe | uVar7;
  uVar1 = *(long *)(param_1 + 0x18) + 1;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    bVar2 = 0;
  }
  else {
    bVar2 = *(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  (**(code **)(*(long *)this + 400))(this,bVar2 & 1);
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  uVar5 = extraout_w10;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    uVar5 = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  *(undefined4 *)(this + 0x3b8) = uVar5;
  uVar1 = (**(code **)(*(long *)this + 0x240))(this);
  if ((uVar1 & 1) != 0) {
    StateManager::SetState(*(StateManager **)(this + 0x498),0x90,0);
  }
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  iVar8 = 0x20;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    iVar8 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    if (iVar8 == 0) goto LAB_10014fdc0;
  }
  do {
    LoadAndAddAura(this,param_1);
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
LAB_10014fdc0:
                    /* WARNING: Could not recover jumptable at 0x00010014fdd8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)this + 0x198))(this);
  return;
}



// ==== LoadFromCreatePacket @ 100122cc4 ====

/* LocatableObject::LoadFromCreatePacket(INetPacket&) */

void __thiscall LocatableObject::LoadFromCreatePacket(LocatableObject *this,INetPacket *param_1)

{
  ulong uVar1;
  double dVar2;
  int iVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  undefined4 uVar12;
  double dVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined4 local_5c;
  undefined4 uStack_58;
  undefined4 local_54;
  
  Object::LoadFromCreatePacket((INetPacket *)this);
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar4 = *(ulong *)(param_1 + 0x28);
  if (uVar5 + 4 <= uVar4) {
    *(undefined4 *)(this + 0x1c4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    uVar5 = *(long *)(param_1 + 0x18) + 4;
    *(ulong *)(param_1 + 0x18) = uVar5;
    uVar4 = *(ulong *)(param_1 + 0x28);
  }
  if (uVar5 + 8 <= uVar4) {
    *(undefined8 *)(this + 0x108) = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar5);
    uVar5 = *(long *)(param_1 + 0x18) + 8;
    *(ulong *)(param_1 + 0x18) = uVar5;
    uVar4 = *(ulong *)(param_1 + 0x28);
  }
  uVar1 = uVar5 + 4;
  uVar12 = 0;
  if (uVar4 < uVar1) {
    uVar14 = 0;
  }
  else {
    uVar14 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar5 + 8;
    uVar5 = uVar1;
    uVar1 = uVar6;
  }
  uVar6 = uVar1;
  if (uVar1 <= uVar4) {
    uVar12 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar1 + 4;
    uVar5 = uVar1;
  }
  fVar9 = 0.0;
  if (uVar4 < uVar6) {
    uVar15 = 0;
    uVar1 = uVar6;
  }
  else {
    uVar15 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar6 + 4;
    uVar5 = uVar6;
  }
  uVar6 = uVar1;
  if (uVar1 <= uVar4) {
    fVar9 = *(float *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar1 + 4;
    uVar5 = uVar1;
  }
  fVar11 = 0.0;
  if (uVar4 < uVar6) {
    fVar10 = 0.0;
    uVar1 = uVar6;
  }
  else {
    fVar10 = *(float *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar6 + 4;
    uVar5 = uVar6;
  }
  if (uVar1 <= uVar4) {
    fVar11 = *(float *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar5 = uVar1;
    uVar1 = uVar1 + 4;
  }
  if (uVar1 <= uVar4) {
    *(undefined4 *)(this + 0xb8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  }
  local_5c = uVar14;
  uStack_58 = uVar12;
  local_54 = uVar15;
  iVar3 = ProtectedVEC3::operator!=((ProtectedVEC3 *)(this + 0x120),&local_5c);
  if (iVar3 != 0) {
    this[0x1bc] = (LocatableObject)0x1;
  }
  local_5c = uVar14;
  uStack_58 = uVar12;
  local_54 = uVar15;
  ProtectedVEC3::operator=((ProtectedVEC3 *)(this + 0x19c),&local_5c);
  *(undefined8 *)(this + 0x128) = *(undefined8 *)(this + 0x1a4);
  *(undefined8 *)(this + 0x120) = *(undefined8 *)(this + 0x19c);
  *(undefined8 *)(this + 0x130) = *(undefined8 *)(this + 0x1ac);
  dVar2 = DAT_100d091e0;
  fVar8 = fVar10 * fVar10 + fVar9 * fVar9 + fVar11 * fVar11;
  fVar7 = SQRT(fVar8);
  dVar13 = (double)ABS(fVar7);
  if (DAT_100d091e0 <= dVar13) {
    if (((*(float *)(this + 0x154) != fVar9) || (*(float *)(this + 0x158) != fVar10)) ||
       (*(float *)(this + 0x15c) != fVar11)) {
      this[0x1bc] = (LocatableObject)0x1;
    }
    *(float *)(this + 0x16c) = fVar9;
    *(float *)(this + 0x170) = fVar10;
    *(float *)(this + 0x174) = fVar11;
    *(undefined4 *)(this + 0x178) = 0;
    if (fVar8 != 0.0) {
      fVar7 = 1.0 / fVar7;
      *(float *)(this + 0x16c) = fVar9 * fVar7;
      *(float *)(this + 0x170) = fVar10 * fVar7;
      *(float *)(this + 0x174) = fVar11 * fVar7;
    }
  }
  if (**(int **)(this + 0x18) == 0x20a) {
    Player::ResetPlayerMove((Player *)this);
  }
  if (dVar2 <= dVar13) {
    *(float *)(this + 0x154) = fVar9;
    *(float *)(this + 0x158) = fVar10;
    *(float *)(this + 0x15c) = fVar11;
    fVar9 = (float)_atan2f(fVar9,fVar11);
    *(float *)(this + 0x17c) = 3.1415927 - fVar9;
    if (1.0 <= fVar10) {
      uVar12 = 0x3fc90fdb;
    }
    else if (fVar10 <= -1.0) {
      uVar12 = 0xbfc90fdb;
    }
    else {
      uVar12 = _asinf(fVar10);
    }
    *(undefined4 *)(this + 0x180) = uVar12;
  }
  return;
}



// ==== LoadFromCreatePacket @ 1001269d0 ====

/* Object::LoadFromCreatePacket(INetPacket&) */

void Object::LoadFromCreatePacket(INetPacket *param_1)

{
  return;
}



