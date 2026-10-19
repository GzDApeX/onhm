// ==== ~CPageAuction @ 1003757f4 ====

/* CPageAuction::~CPageAuction() */

void __thiscall CPageAuction::~CPageAuction(CPageAuction *this)

{
  *(undefined ***)this = &PTR_ShowEffectFinish_100e904f0;
  *(undefined ***)(this + 600) = &PTR_FUN_100e90678;
  DlgBase::Release((DlgBase *)this);
  if (*(long **)(this + 0x3c8) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x3c8) + 0x18))();
    *(undefined8 *)(this + 0x3c8) = 0;
  }
  if (*(long **)(this + 0x3d0) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x3d0) + 0x18))();
    *(undefined8 *)(this + 0x3d0) = 0;
  }
  if (*(long **)(this + 0x3d8) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x3d8) + 0x18))();
    *(undefined8 *)(this + 0x3d8) = 0;
  }
  *(undefined8 *)(this + 0x3c0) = 0;
  if (*(void **)(this + 0x8a8) != (void *)0x0) {
    operator_delete(*(void **)(this + 0x8a8));
    *(undefined8 *)(this + 0x8a8) = 0;
  }
  FUN_100378fec(this + 0x5b0);
  Item::~Item((Item *)(this + 0x488));
  *(undefined ***)(this + 0x340) = &PTR_FUN_100e7ec30;
  if ((char)this[0x38f] < '\0') {
    operator_delete(*(void **)(this + 0x378));
  }
  *(undefined ***)(this + 0x2d8) = &PTR_FUN_100e7ec30;
  if ((char)this[0x327] < '\0') {
    operator_delete(*(void **)(this + 0x310));
  }
  DlgBase::~DlgBase((DlgBase *)this);
  return;
}
