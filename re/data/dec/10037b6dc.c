// ==== UpdateUI @ 10037b6dc ====

/* CPageAuctionList::UpdateUI() */

void __thiscall CPageAuctionList::UpdateUI(CPageAuctionList *this)

{
  int iVar1;
  Hero *pHVar2;
  undefined1 uVar3;
  long *plVar4;
  
  FUN_10037bcdc(this + 0x348);
  plVar4 = *(long **)(this + 0x630);
  *(undefined1 *)(*(long *)(*plVar4 + 0x18) + 0x103) = 0;
  *(undefined1 *)(*(long *)(plVar4[7] + 0x18) + 0x103) = 0;
  pHVar2 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (pHVar2 != (Hero *)0x0) {
    iVar1 = Hero::GetMoney(pHVar2,0);
    if ((pHVar2[0x7ebc] == (Hero)0x1) && (0 < *(int *)(pHVar2 + 0x7eb4))) {
      MenuUI::CAuctionFootnote::SetValue((int)this + 0x2c8,iVar1,*(int *)(this + 0x658));
      uVar3 = 1;
    }
    else {
      MenuUI::CAuctionFootnote::SetValue((int)this + 0x2c8,iVar1,0);
      uVar3 = 0;
    }
    *(undefined1 *)(*(long *)(this + 0x2c8) + 0x103) = uVar3;
  }
  return;
}
