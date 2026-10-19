// ==== InitFocusedItems @ 10037e540 ====

/* CPageBid::InitFocusedItems() */

void __thiscall CPageBid::InitFocusedItems(CPageBid *this)

{
  DlgBase::ClearControllerItems((DlgBase *)this);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x2e8),false,1);
  DlgBase::PushControllerItemFromChild((DlgBase *)this,(DlgBase *)(this + 0x818),1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x2d8),false,1);
  DlgBase::PushControllerItemFromChild((DlgBase *)this,(DlgBase *)(this + 0xae8),1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x3f0),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x2c8),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x2d0),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x2e0),false,1);
  DlgBase::PushControllerItemFromChild((DlgBase *)this,(DlgBase *)(this + 0xdb8),1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x458),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x2f0),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x2f8),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x300),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x308),false,1);
  DlgBase::PushControllerItem((DlgBase *)this,*(character **)(this + 0x310),false,1);
  DlgBase::PushControllerItemFromChild((DlgBase *)this,(DlgBase *)(this + 0x4b0),1);
  return;
}
