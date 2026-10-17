// ==== ItemStorage @ 1001206e4 ====

/* ItemStorage::ItemStorage(Hero*) */

ItemStorage * __thiscall ItemStorage::ItemStorage(ItemStorage *this,Hero *param_1)

{
  *(undefined ***)this = &PTR__ItemStorage_100e77828;
  *(Hero **)(this + 8) = param_1;
  *(undefined4 *)(this + 0xf00) = 0;
  _bzero(this + 0x10,0xeec);
  return this;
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



// ==== GetSlotTag @ 100bbe7bc ====

/* ItemPrototype::GetSlotTag() const */

bool __thiscall ItemPrototype::GetSlotTag(ItemPrototype *this)

{
  return *(int *)(this + 4) == 3;
}



