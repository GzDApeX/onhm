// ==== PopupComboBoxCallback @ 10037d98c ====

/* CPageBid::PopupComboBoxCallback(void*, int) */

void __thiscall CPageBid::PopupComboBoxCallback(CPageBid *this,void *param_1,int param_2)

{
  long *plVar1;
  undefined8 uVar2;
  long *plVar3;
  undefined4 uVar4;
  long *plVar5;
  
  if (param_2 == 0) {
    plVar1 = (long *)MenuUI::CBidTypeData::GetData
                               ((CBidTypeData *)(this + 0xd88),*(int *)(this + 0xda8));
    if (plVar1 == (long *)0x0) {
      return;
    }
    if (*(char *)((long)plVar1 + 0x17) < '\0') {
      plVar1 = (long *)*plVar1;
    }
    BaseMenu::SetSWFTextLengthProtect
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x2a0),
               plVar1,DAT_100ff08c0,1);
    if (*(uint *)(this + 0xda8) < 0xc) {
      *(uint *)(this + 0x1058) = *(uint *)(this + 0xda8);
    }
    *(undefined4 *)(this + 0x1180) = 0;
    FUN_10037d884(this + 0xdb8);
    *(undefined4 *)(this + 0x1180) = 0;
    *(undefined1 *)(*(long *)(this + 0x1020) + 0x103) = 0;
    uVar4 = 0;
    if (*(long *)(this + 0x1188) != 0) {
      uVar2 = MenuUI::CBidSubTypeData::GetData((CBidSubTypeData *)(this + 0x1058),0);
      (**(code **)(**(long **)(this + 0x1188) + 0x10))(*(long **)(this + 0x1188),uVar2);
      uVar4 = *(undefined4 *)(this + 0x1180);
    }
    *(undefined4 *)(this + 0x7e8) = *(undefined4 *)(this + 0xda8);
  }
  else {
    if (param_2 != 1) {
      if (param_2 != 2) {
        return;
      }
      plVar1 = (long *)MenuUI::CBidQualityData::GetData
                                 ((CBidQualityData *)(this + 0xab8),*(int *)(this + 0xad8));
      if (plVar1 == (long *)0x0) {
        return;
      }
      plVar3 = plVar1;
      if (*(char *)((long)plVar1 + 0x1c) == '\x01') {
        if (*(char *)((long)plVar1 + 0x17) < '\0') {
          plVar3 = (long *)*plVar1;
          plVar5 = (long *)((long)&DAT_100ff08fe + 2);
        }
        else {
          plVar5 = (long *)((long)&DAT_100ff08fe + 2);
        }
      }
      else {
        if (*(char *)((long)plVar1 + 0x17) < '\0') {
          plVar3 = (long *)*plVar1;
        }
        plVar5 = plVar1 + 3;
      }
      BaseMenu::SetSWFTextLengthProtect
                ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x2b0),
                 plVar3,(int)*plVar5,1);
      *(int *)(this + 0x7f0) = (int)plVar1[4];
      return;
    }
    plVar1 = (long *)MenuUI::CBidSubTypeData::GetData
                               ((CBidSubTypeData *)(this + 0x1058),*(int *)(this + 0x1180));
    if (plVar1 == (long *)0x0) {
      return;
    }
    if (*(char *)((long)plVar1 + 0x17) < '\0') {
      plVar1 = (long *)*plVar1;
    }
    BaseMenu::SetSWFTextLengthProtect
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x2a8),
               plVar1,DAT_100ff08c0,1);
    uVar4 = *(undefined4 *)(this + 0x1180);
  }
  *(undefined4 *)(this + 0x7ec) = uVar4;
  return;
}
