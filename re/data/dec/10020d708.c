// ==== ~DlgDuel @ 10020d708 ====

/* DlgDuel::~DlgDuel() */

void __thiscall DlgDuel::~DlgDuel(DlgDuel *this)

{
  *(undefined ***)this = &PTR_ShowEffectFinish_100e80a28;
  DlgBase::Release((DlgBase *)this);
  DlgBase::~DlgBase((DlgBase *)this);
  return;
}
