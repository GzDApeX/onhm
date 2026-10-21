// ==== HandleServerMsg @ 100332658 ====

/* CGemEmbed::HandleServerMsg() */

void __thiscall CGemEmbed::HandleServerMsg(CGemEmbed *this)

{
  long lVar1;
  long *plVar2;
  undefined *puVar3;
  long *plVar4;
  long *plVar5;
  
  puVar3 = PTR_s_instance_100f7db78;
  plVar5 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x398);
  plVar2 = plVar5 + 0x4b;
  plVar4 = plVar2;
  lVar1 = 0;
  if (*(long *)(this + 8) != 0) {
    lVar1 = *(long *)(this + 8) + 600;
  }
  do {
    plVar4 = (long *)plVar4[1];
    if (plVar4 == plVar2) goto LAB_1003326c8;
  } while (plVar4[2] != lVar1);
  lVar1 = *plVar4;
  plVar2 = (long *)plVar4[1];
  *(long **)(lVar1 + 8) = plVar2;
  *plVar2 = lVar1;
  plVar5[0x4d] = plVar5[0x4d] + -1;
  operator_delete(plVar4);
LAB_1003326c8:
  if ((plVar5[1] != 0) && (*(char *)(plVar5[1] + 0x103) == '\x01')) {
    (**(code **)(*plVar5 + 0x88))(plVar5,0,1);
  }
  DlgItemInfo::HideInfo(SUB81(*(undefined8 *)(*(long *)puVar3 + 800),0),true);
  _ResetItemSlotShow(this);
  *(undefined4 *)(this + 0x1e8) = 1;
  *(undefined1 *)(*(long *)(this + 0x18) + 0x103) = 1;
  *(undefined1 *)(*(long *)(this + 0x78) + 0x103) = 0;
  *(undefined1 *)(*(long *)(this + 0x90) + 0x103) = 0;
  return;
}
