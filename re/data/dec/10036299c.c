// ==== UpdateHeroAccPropValue @ 10036299c ====

/* IGM::UpdateHeroAccPropValue() */

void __thiscall IGM::UpdateHeroAccPropValue(IGM *this)

{
  IGM *pIVar1;
  long lVar2;
  Item *this_00;
  long lVar3;
  long lVar4;
  
  pIVar1 = this + 0x6f4;
  *(undefined8 *)(this + 0x7e4) = 0;
  *(undefined8 *)(this + 0x7cc) = 0;
  *(undefined8 *)(this + 0x7c4) = 0;
  *(undefined8 *)(this + 0x7dc) = 0;
  *(undefined8 *)(this + 0x7d4) = 0;
  *(undefined8 *)(this + 0x7ac) = 0;
  *(undefined8 *)(this + 0x7a4) = 0;
  *(undefined8 *)(this + 0x7bc) = 0;
  *(undefined8 *)(this + 0x7b4) = 0;
  *(undefined8 *)(this + 0x78c) = 0;
  *(undefined8 *)(this + 0x784) = 0;
  *(undefined8 *)(this + 0x79c) = 0;
  *(undefined8 *)(this + 0x794) = 0;
  *(undefined8 *)(this + 0x76c) = 0;
  *(undefined8 *)(this + 0x764) = 0;
  *(undefined8 *)(this + 0x77c) = 0;
  *(undefined8 *)(this + 0x774) = 0;
  *(undefined8 *)(this + 0x74c) = 0;
  *(undefined8 *)(this + 0x744) = 0;
  *(undefined8 *)(this + 0x75c) = 0;
  *(undefined8 *)(this + 0x754) = 0;
  *(undefined8 *)(this + 0x72c) = 0;
  *(undefined8 *)(this + 0x724) = 0;
  *(undefined8 *)(this + 0x73c) = 0;
  *(undefined8 *)(this + 0x734) = 0;
  *(undefined8 *)(this + 0x70c) = 0;
  *(undefined8 *)(this + 0x704) = 0;
  *(undefined8 *)(this + 0x71c) = 0;
  *(undefined8 *)(this + 0x714) = 0;
  *(undefined8 *)(this + 0x6fc) = 0;
  *(undefined8 *)pIVar1 = 0;
  lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar4 = 0;
  lVar2 = *(long *)(lVar2 + 0x8900);
  do {
    this_00 = *(Item **)(lVar2 + 0x70 + lVar4);
    if ((this_00 != (Item *)0x0) && (lVar3 = Item::GetProto(this_00), lVar3 != 0)) {
      if (0 < *(int *)(lVar3 + 0x74)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x70) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x70) * 4) + *(int *)(lVar3 + 0x74);
      }
      if (0 < *(int *)(lVar3 + 0x7c)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x78) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x78) * 4) + *(int *)(lVar3 + 0x7c);
      }
      if (0 < *(int *)(lVar3 + 0x84)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x80) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x80) * 4) + *(int *)(lVar3 + 0x84);
      }
      if (0 < *(int *)(lVar3 + 0x8c)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x88) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x88) * 4) + *(int *)(lVar3 + 0x8c);
      }
      if (0 < *(int *)(lVar3 + 0x94)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x90) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x90) * 4) + *(int *)(lVar3 + 0x94);
      }
      if (0 < *(int *)(lVar3 + 0x9c)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x98) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x98) * 4) + *(int *)(lVar3 + 0x9c);
      }
      if (0 < *(int *)(lVar3 + 0xa4)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0xa0) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0xa0) * 4) + *(int *)(lVar3 + 0xa4);
      }
      if (0 < *(int *)(lVar3 + 0xac)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0xa8) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0xa8) * 4) + *(int *)(lVar3 + 0xac);
      }
      if (0 < *(int *)(lVar3 + 0xb4)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0xb0) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0xb0) * 4) + *(int *)(lVar3 + 0xb4);
      }
    }
    lVar4 = lVar4 + 8;
  } while (lVar4 != 0xa0);
  return;
}
