// ==== ~CPageBid @ 10037c734 ====

/* CPageBid::~CPageBid() */

void __thiscall CPageBid::~CPageBid(CPageBid *this)

{
  CPageBid CVar1;
  
  *(undefined ***)this = &PTR_ShowEffectFinish_100e90d48;
  *(undefined ***)(this + 600) = &PTR_FUN_100e90ed0;
  if (*(long **)(this + 0x1190) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x1190) + 8))();
    *(undefined8 *)(this + 0x1190) = 0;
  }
  FUN_1003814ac(this + 0xdb8);
  FUN_100381388(this + 0xae8);
  FUN_100381278(this + 0x818);
  if ((char)this[0x817] < '\0') {
    operator_delete(*(void **)(this + 0x800));
    CVar1 = this[0x7df];
  }
  else {
    CVar1 = this[0x7df];
  }
  if ((char)CVar1 < '\0') {
    operator_delete(*(void **)(this + 0x7c8));
  }
  FUN_100381170(this + 0x4b0);
  *(undefined ***)(this + 0x448) = &PTR_FUN_100e7ec30;
  if ((char)this[0x497] < '\0') {
    operator_delete(*(void **)(this + 0x480));
  }
  *(undefined ***)(this + 0x3e0) = &PTR_FUN_100e7ec30;
  if ((char)this[0x42f] < '\0') {
    operator_delete(*(void **)(this + 0x418));
  }
  DlgBase::~DlgBase((DlgBase *)this);
  return;
}
