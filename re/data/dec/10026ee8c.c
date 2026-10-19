// ==== WriteLetter @ 10026ee8c ====

/* DlgMailBox::WriteLetter() */

void __thiscall DlgMailBox::WriteLetter(DlgMailBox *this)

{
  long *plVar1;
  DlgMailWrite *pDVar2;
  undefined1 local_50;
  undefined7 uStack_4f;
  char local_39;
  undefined1 local_38;
  undefined7 uStack_37;
  char local_21;
  
  plVar1 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x4c0);
  pDVar2 = *(DlgMailWrite **)(*(long *)PTR_s_instance_100f7db78 + 0x4c8);
  if (plVar1 != (long *)0x0) {
    (**(code **)(*plVar1 + 0x88))(plVar1,0,1);
  }
  (**(code **)(*(long *)pDVar2 + 0x88))(pDVar2,1,1);
  local_21 = '\0';
  local_38 = 0;
  local_39 = '\0';
  local_50 = 0;
  DlgMailWrite::CreateNewLetter(pDVar2,&local_38,&local_50,DAT_100fe9af0,0,0,0,0,0);
  ButtonUnit::SetState((ButtonUnit *)(this + 0x280),0);
  if (local_39 < '\0') {
    operator_delete((void *)CONCAT71(uStack_4f,local_50));
  }
  if (local_21 < '\0') {
    operator_delete((void *)CONCAT71(uStack_37,local_38));
  }
  return;
}
