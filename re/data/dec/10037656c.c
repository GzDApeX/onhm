// ==== SetTagType @ 10037656c ====

/* CPageAuction::SetTagType(SlotTabType) */

void __thiscall CPageAuction::SetTagType(CPageAuction *this,uint param_2)

{
  long *plVar1;
  
  if (*(BaseBag **)(this + 0x3c8) != (BaseBag *)0x0) {
    BaseBag::SetBagTab(*(BaseBag **)(this + 0x3c8),param_2);
  }
  if (*(BaseBag **)(this + 0x3d0) != (BaseBag *)0x0) {
    BaseBag::SetBagTab(*(BaseBag **)(this + 0x3d0),param_2);
  }
  if (*(BaseBag **)(this + 0x3d8) != (BaseBag *)0x0) {
    BaseBag::SetBagTab(*(BaseBag **)(this + 0x3d8),param_2);
  }
  BagTab::SetTab(*(BagTab **)(this + 0x8a8),param_2);
  *(uint *)(this + 0x8a0) = param_2;
  plVar1 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
                    /* WARNING: Could not recover jumptable at 0x0001003765e0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*plVar1 + 0x3b0))();
  return;
}
