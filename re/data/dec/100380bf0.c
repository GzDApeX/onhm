// ==== UpdateUI @ 100380bf0 ====

/* CPageBid::UpdateUI() */

void __thiscall CPageBid::UpdateUI(CPageBid *this)

{
  int iVar1;
  Hero *pHVar2;
  undefined1 uVar3;
  long *plVar4;
  
  FUN_1003819c8(this + 0x4b0);
  plVar4 = *(long **)(this + 0x798);
  *(undefined1 *)(*(long *)(*plVar4 + 0x18) + 0x103) = 0;
  *(undefined1 *)(*(long *)(plVar4[6] + 0x18) + 0x103) = 0;
  pHVar2 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (pHVar2 != (Hero *)0x0) {
    iVar1 = Hero::GetMoney(pHVar2,0);
    if ((pHVar2[0x7ebc] == (Hero)0x1) && (0 < *(int *)(pHVar2 + 0x7eb4))) {
      *(undefined1 *)(*(long *)(this + 0x2b8) + 0x103) = 0;
      MenuUI::CAuctionFootnote::SetValue((int)this + 0x360,iVar1,*(int *)(this + 0x7c0));
      uVar3 = 1;
    }
    else {
      *(undefined1 *)(*(long *)(this + 0x2b8) + 0x103) = 1;
      MenuUI::CAuctionFootnote::SetValue((int)this + 0x360,iVar1,0);
      uVar3 = 0;
    }
    *(undefined1 *)(*(long *)(this + 0x360) + 0x103) = uVar3;
  }
  return;
}
