// ==== UpdateUI @ 10036ccb4 ====

/* MenuUI::CItemAuctionList::UpdateUI() */

void __thiscall MenuUI::CItemAuctionList::UpdateUI(CItemAuctionList *this)

{
  undefined4 *puVar1;
  uint uVar2;
  long lVar3;
  undefined1 uVar4;
  long lVar5;
  CItemAuctionList *pCVar6;
  CSubItemRemainTime *this_00;
  
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar3 != 0) {
    uVar2 = *(uint *)(this + 8);
    if (((((int)uVar2 < 0) || (*(char *)(lVar3 + 0x7ebc) != '\x01')) ||
        ((int)*(uint *)(lVar3 + 0x7eb4) < 1)) ||
       ((0x18 < uVar2 || (*(uint *)(lVar3 + 0x7eb4) <= uVar2)))) {
      *(undefined4 *)(this + 8) = 0xffffffff;
      *(undefined8 *)(this + 0x10) = 0;
      lVar3 = *(long *)(this + 0x18);
      if (lVar3 == 0) {
        return;
      }
      uVar4 = 0;
    }
    else {
      lVar5 = lVar3 + (ulong)uVar2 * 0x70;
      *(ulong *)(this + 0x38) = lVar3 + (ulong)uVar2 * 0x100 + 0x1240;
      pCVar6 = this + 0x30;
      (**(code **)(*(long *)pCVar6 + 0x38))(pCVar6);
      FUN_10036c934(pCVar6);
      *(undefined4 *)(this + 0xb8) = *(undefined4 *)(lVar3 + 0x7ecc);
      *(undefined4 *)(this + 0xbc) = *(undefined4 *)(lVar5 + 0x774);
      this_00 = (CSubItemRemainTime *)(this + 0xb0);
      (**(code **)(*(long *)this_00 + 0x38))(this_00);
      (**(code **)(*(long *)this_00 + 0x40))(this_00);
      CSubItemRemainTime::UpdateUI(this_00);
      *(undefined4 *)(this + 0xd8) = *(undefined4 *)(lVar5 + 0x764);
      pCVar6 = this + 0xd0;
      (**(code **)(*(long *)pCVar6 + 0x38))(pCVar6);
      puVar1 = &DAT_100ff02d8;
      if (*(int *)(lVar5 + 0x778) != 0) {
        puVar1 = &DAT_100ff02cc;
      }
      *(undefined4 *)(this + 0xdc) = *puVar1;
      (**(code **)(*(long *)pCVar6 + 0x40))(pCVar6);
      uVar2 = *(uint *)(this + 0xd8);
      lVar3 = *(long *)(this + 0xf8);
      if (uVar2 < 100) {
        *(undefined1 *)(lVar3 + 0x103) = 0;
        if (*(long *)(this + 0xf0) != 0) {
          *(undefined1 *)(*(long *)(this + 0xf0) + 0x103) = 1;
        }
      }
      else {
        *(undefined1 *)(lVar3 + 0x103) = 1;
        if (*(long *)(this + 0xf0) != 0) {
          *(undefined1 *)(*(long *)(this + 0xf0) + 0x103) = 0;
        }
        CPrice::_SetPrice((uint)(this + 0xf8),SUB41(uVar2,0),
                          (SColor *)(ulong)(this[0x138] == (CItemAuctionList)0x1));
      }
      *(undefined4 *)(this + 0x148) = *(undefined4 *)(lVar5 + 0x768);
      (**(code **)(*(long *)(this + 0x140) + 0x38))(this + 0x140);
      *(undefined4 *)(this + 0x14c) = DAT_100ff02d8;
      (**(code **)(*(long *)(this + 0x140) + 0x40))(this + 0x140);
      uVar2 = *(uint *)(this + 0x148);
      if (uVar2 < 100) {
        *(undefined1 *)(*(long *)(this + 0x168) + 0x103) = 0;
        if (*(long *)(this + 0x160) != 0) {
          *(undefined1 *)(*(long *)(this + 0x160) + 0x103) = 1;
        }
      }
      else {
        *(undefined1 *)(*(long *)(this + 0x168) + 0x103) = 1;
        if (*(long *)(this + 0x160) != 0) {
          *(undefined1 *)(*(long *)(this + 0x160) + 0x103) = 0;
        }
        CPrice::_SetPrice((int)this + 0x168,SUB41(uVar2,0),
                          (SColor *)(ulong)(this[0x1a8] == (CItemAuctionList)0x1));
      }
      lVar3 = *(long *)(this + 0x18);
      uVar4 = 1;
    }
    *(undefined1 *)(lVar3 + 0x103) = uVar4;
  }
  return;
}
