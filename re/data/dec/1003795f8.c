// ==== ~CPageAuctionList @ 1003795f8 ====

/* CPageAuctionList::~CPageAuctionList() */

void __thiscall CPageAuctionList::~CPageAuctionList(CPageAuctionList *this)

{
  *(undefined ***)this = &PTR_ShowEffectFinish_100e90910;
  *(undefined ***)(this + 600) = &PTR_FUN_100e90a98;
  if (*(long **)(this + 0x668) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x668) + 8))();
    *(undefined8 *)(this + 0x668) = 0;
  }
  FUN_10037b938(this + 0x348);
  DlgBase::~DlgBase((DlgBase *)this);
  return;
}
