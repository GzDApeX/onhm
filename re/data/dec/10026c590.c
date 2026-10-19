// ==== RemoveAttach @ 10026c590 ====

/* DlgMailAttach::RemoveAttach(unsigned int, unsigned int) */

undefined8 __thiscall DlgMailAttach::RemoveAttach(DlgMailAttach *this,uint param_1,uint param_2)

{
  char cVar1;
  DlgMailBox *this_00;
  long lVar2;
  undefined8 uVar3;
  MailSystem *this_01;
  
  lVar2 = *(long *)(this + 0x270);
  if ((((param_1 == 0) || (lVar2 == 0)) || (param_1 != *(uint *)(lVar2 + 8))) &&
     (((param_2 == 0 || (lVar2 == 0)) || (*(uint *)(lVar2 + 0x24) != param_2)))) {
    lVar2 = *(long *)(this + 0x280);
    if ((((param_1 == 0) || (lVar2 == 0)) || (param_1 != *(uint *)(lVar2 + 8))) &&
       (((param_2 == 0 || (lVar2 == 0)) || (*(uint *)(lVar2 + 0x24) != param_2)))) {
      lVar2 = *(long *)(this + 0x290);
      if ((((param_1 == 0) || (lVar2 == 0)) || (param_1 != *(uint *)(lVar2 + 8))) &&
         (((param_2 == 0 || (lVar2 == 0)) || (*(uint *)(lVar2 + 0x24) != param_2)))) {
        lVar2 = *(long *)(this + 0x2a0);
        if ((((param_1 == 0) || (lVar2 == 0)) || (param_1 != *(uint *)(lVar2 + 8))) &&
           (((param_2 == 0 || (lVar2 == 0)) || (*(uint *)(lVar2 + 0x24) != param_2)))) {
          lVar2 = *(long *)(this + 0x2b0);
          if (((param_1 == 0) || (lVar2 == 0)) || (param_1 != *(uint *)(lVar2 + 8))) {
            uVar3 = 0;
            if ((param_2 == 0) || (lVar2 == 0)) goto LAB_10026c6b0;
            if (*(uint *)(lVar2 + 0x24) != param_2) {
              uVar3 = 0;
              goto LAB_10026c6b0;
            }
          }
          lVar2 = 4;
        }
        else {
          lVar2 = 3;
        }
      }
      else {
        lVar2 = 2;
      }
    }
    else {
      lVar2 = 1;
    }
  }
  else {
    lVar2 = 0;
  }
  *(undefined8 *)(this + lVar2 * 0x10 + 0x270) = 0;
  uVar3 = 1;
LAB_10026c6b0:
  this_01 = *(MailSystem **)(*(long *)PTR_s_instance_100f7db88 + 400);
  cVar1 = *(long *)(this + 0x270) != 0;
  if (*(long *)(this + 0x280) != 0) {
    cVar1 = cVar1 + '\x01';
  }
  if (*(long *)(this + 0x290) != 0) {
    cVar1 = cVar1 + '\x01';
  }
  if (*(long *)(this + 0x2a0) != 0) {
    cVar1 = cVar1 + '\x01';
  }
  if ((cVar1 == '\0' && *(long *)(this + 0x2b0) == 0) && this_01 != (MailSystem *)0x0) {
    this_00 = *(DlgMailBox **)(*(long *)PTR_s_instance_100f7db78 + 0x4b8);
    if (this_00 != (DlgMailBox *)0x0) {
      DlgMailBox::StartRequestMail(this_00,*(ulonglong *)(this_00 + 0xd8));
    }
    MailSystem::SendGetMailListRequest(this_01,false);
  }
  return uVar3;
}
