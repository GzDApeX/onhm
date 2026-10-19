// ==== ~DlgAuction @ 1001c21b0 ====

/* DlgAuction::~DlgAuction() */

void __thiscall DlgAuction::~DlgAuction(DlgAuction *this)

{
  void *pvVar1;
  
  *(undefined ***)this = &PTR_ShowEffectFinish_100e7d980;
  if (*(long **)(this + 600) != (long *)0x0) {
    (**(code **)(**(long **)(this + 600) + 0x18))();
    *(undefined8 *)(this + 600) = 0;
  }
  if (*(long **)(this + 0x260) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x260) + 0x18))();
    *(undefined8 *)(this + 0x260) = 0;
  }
  if (*(long **)(this + 0x268) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x268) + 0x18))();
    *(undefined8 *)(this + 0x268) = 0;
  }
  pvVar1 = (void *)DlgBase::~DlgBase((DlgBase *)this);
  operator_delete(pvVar1);
  return;
}
