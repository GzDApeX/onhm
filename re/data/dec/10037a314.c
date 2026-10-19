// ==== InitFocusedItems @ 10037a314 ====

/* CPageAuctionList::InitFocusedItems() */

void __thiscall CPageAuctionList::InitFocusedItems(CPageAuctionList *this)

{
  DlgBase::ClearControllerItems((DlgBase *)this);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x260),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x270),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x280),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x290),false,1);
  DlgBase::PushControllerItemFromChild((DlgBase *)this,(DlgBase *)(this + 0x348),1);
  return;
}
