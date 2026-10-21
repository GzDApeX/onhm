// ==== Show @ 100225898 ====

/* DlgGuildCreate::Show(bool, bool) */

void __thiscall DlgGuildCreate::Show(DlgGuildCreate *this,bool param_1,bool param_2)

{
  DlgBase::Show((DlgBase *)this,param_1,param_2);
  if (!param_1) {
    *(undefined8 *)(this + 0x2d8) = 0;
  }
  return;
}
