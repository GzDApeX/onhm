// ==== Release @ 10028a2b8 ====

/* DlgPVPTopList::Release() */

void __thiscall DlgPVPTopList::Release(DlgPVPTopList *this)

{
  void *pvVar1;
  
  if (*(long *)(this + 0x228) != 0) {
    pvVar1 = (void *)FUN_100188ea4();
    operator_delete(pvVar1);
    *(undefined8 *)(this + 0x228) = 0;
  }
  this[0x256] = (DlgPVPTopList)0x0;
  std::string::assign((char *)(this + 0x2e0));
  *(undefined8 *)(this + 0x2f8) = 0;
  std::string::assign((char *)(this + 0x300));
  *(undefined2 *)(this + 0x318) = 0xff00;
  *(undefined4 *)(this + 0x31c) = 0;
  *(undefined2 *)(this + 800) = 0;
  *(undefined8 *)(this + 0x32c) = 0;
  *(undefined8 *)(this + 0x324) = 0;
  *(undefined4 *)(this + 0x334) = 0;
  std::string::assign((char *)(this + 0x338));
  *(undefined2 *)(this + 0x350) = 0xff00;
  *(undefined4 *)(this + 0x354) = 0;
  *(undefined2 *)(this + 0x358) = 0;
  *(undefined8 *)(this + 0x35c) = 0;
  *(undefined4 *)(this + 0x364) = 0;
  return;
}
