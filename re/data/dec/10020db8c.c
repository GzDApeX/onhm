// ==== EndDuel @ 10020db8c ====

/* DlgDuel::EndDuel() */

void __thiscall DlgDuel::EndDuel(DlgDuel *this)

{
  undefined *puVar1;
  long lVar2;
  
  this[0x259] = (DlgDuel)0x0;
  this[0x256] = (DlgDuel)0x0;
  puVar1 = PTR_s_instance_100f7db78;
  lVar2 = *(long *)PTR_s_instance_100f7db78;
  if (*(DlgMsgBox **)(lVar2 + 0x3d0) != (DlgMsgBox *)0x0) {
    DlgMsgBox::CancelMsg(*(DlgMsgBox **)(lVar2 + 0x3d0),this);
    lVar2 = *(long *)puVar1;
  }
  if (*(DlgMsgTimer **)(lVar2 + 0x458) != (DlgMsgTimer *)0x0) {
    DlgMsgTimer::CancelMsg(*(DlgMsgTimer **)(lVar2 + 0x458),this);
    return;
  }
  return;
}
