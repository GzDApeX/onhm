// ==== InitCurrentAndNewHeroAppear @ 1000ddad0 ====

/* ChangeOutward::InitCurrentAndNewHeroAppear() */

void __thiscall ChangeOutward::InitCurrentAndNewHeroAppear(ChangeOutward *this)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined4 uVar7;
  long lVar8;
  
  lVar8 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar8 != 0) {
    uVar1 = *(undefined4 *)(*(long *)(lVar8 + 0x18) + 0x14);
    *(undefined4 *)this = uVar1;
    uVar2 = *(undefined4 *)(*(long *)(lVar8 + 0x18) + 0x10);
    *(undefined4 *)(this + 4) = uVar2;
    uVar3 = *(undefined4 *)(*(long *)(lVar8 + 0x18) + 0x88);
    *(undefined4 *)(this + 8) = uVar3;
    uVar4 = *(uint *)(*(long *)(lVar8 + 0x18) + 0x8c);
    *(uint *)(this + 0xc) = uVar4;
    uVar5 = *(undefined4 *)(*(long *)(lVar8 + 0x18) + 0x90);
    *(undefined4 *)(this + 0x10) = uVar5;
    uVar6 = *(uint *)(*(long *)(lVar8 + 0x18) + 0x94);
    *(uint *)(this + 0x14) = uVar6;
    uVar7 = *(undefined4 *)(*(long *)(lVar8 + 0x18) + 0x13c);
    *(undefined4 *)(this + 0x18) = uVar7;
    *(undefined4 *)(this + 0x1c) = uVar1;
    *(undefined4 *)(this + 0x20) = uVar2;
    *(undefined4 *)(this + 0x24) = uVar3;
    if (7 < uVar4) {
      uVar4 = 8;
    }
    *(uint *)(this + 0x28) = uVar4;
    *(undefined4 *)(this + 0x2c) = uVar5;
    if (8 < uVar6) {
      uVar6 = 9;
    }
    *(uint *)(this + 0x30) = uVar6;
    *(undefined4 *)(this + 0x34) = uVar7;
  }
  return;
}
