// ==== ~DlgPVPTopList @ 100289218 ====

/* DlgPVPTopList::~DlgPVPTopList() */

void __thiscall DlgPVPTopList::~DlgPVPTopList(DlgPVPTopList *this)

{
  DlgPVPTopList DVar1;
  void *pvVar2;
  
  *(undefined ***)this = &PTR_ShowEffectFinish_100e88008;
  Release(this);
  if ((char)this[0x34f] < '\0') {
    operator_delete(*(void **)(this + 0x338));
    DVar1 = this[0x317];
  }
  else {
    DVar1 = this[0x317];
  }
  if ((char)DVar1 < '\0') {
    operator_delete(*(void **)(this + 0x300));
    DVar1 = this[0x2f7];
  }
  else {
    DVar1 = this[0x2f7];
  }
  if ((char)DVar1 < '\0') {
    operator_delete(*(void **)(this + 0x2e0));
    pvVar2 = *(void **)(this + 0x260);
  }
  else {
    pvVar2 = *(void **)(this + 0x260);
  }
  if (pvVar2 != (void *)0x0) {
    *(void **)(this + 0x268) = pvVar2;
    operator_delete(pvVar2);
  }
  DlgBase::~DlgBase((DlgBase *)this);
  return;
}
