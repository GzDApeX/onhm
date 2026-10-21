// ==== ~DlgDuel @ 10020d770 ====

/* DlgDuel::~DlgDuel() */

void __thiscall DlgDuel::~DlgDuel(DlgDuel *this)

{
  void *pvVar1;
  
  *(undefined ***)this = &PTR_ShowEffectFinish_100e80a28;
  DlgBase::Release((DlgBase *)this);
  pvVar1 = (void *)DlgBase::~DlgBase((DlgBase *)this);
  operator_delete(pvVar1);
  return;
}
