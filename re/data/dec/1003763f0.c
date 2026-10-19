// ==== PopupComboBoxCallback @ 1003763f0 ====

/* CPageAuction::PopupComboBoxCallback(void*, int) */

void __thiscall CPageAuction::PopupComboBoxCallback(CPageAuction *this,void *param_1,int param_2)

{
  long *plVar1;
  long *plVar2;
  
  if (param_2 != 0) {
    return;
  }
  plVar1 = (long *)MenuUI::CAuctionTimeData::GetData
                             ((CAuctionTimeData *)(this + 0x850),*(int *)(this + 0x870));
  if (plVar1 != (long *)0x0) {
    plVar2 = plVar1;
    if (*(char *)((long)plVar1 + 0x17) < '\0') {
      plVar2 = (long *)*plVar1;
    }
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x2a0),
               plVar2,0,0,0);
    *(int *)(this + 0x5a0) = (int)plVar1[4];
  }
  return;
}
