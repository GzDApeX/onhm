// ==== ResetAuction @ 100377c1c ====

/* CPageAuction::ResetAuction() */

void __thiscall CPageAuction::ResetAuction(CPageAuction *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  
  *(undefined4 *)(this + 0x5a8) = 0;
  *(undefined8 *)(this + 0x590) = 0;
  *(undefined8 *)(this + 0x588) = 0;
  *(undefined8 *)(this + 0x5a0) = 0;
  *(undefined8 *)(this + 0x598) = 0;
  *(undefined4 *)(this + 0x870) = 0;
  *(undefined1 *)(*(long *)(this + 0x818) + 0x103) = 0;
  if (*(long *)(this + 0x878) != 0) {
    uVar2 = MenuUI::CAuctionTimeData::GetData((CAuctionTimeData *)(this + 0x850),0);
    (**(code **)(**(long **)(this + 0x878) + 0x10))(*(long **)(this + 0x878),uVar2);
  }
  puVar1 = PTR_s_instance_100f7db78;
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x260),"",0,
             0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x278),"",0,0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x280),"",0,0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x288),"",0,0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x290),"",0,0,0);
  BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x460),*(undefined8 *)(this + 0x430),"",0,0,0);
  if (*(long *)(this + 0x438) != 0) {
    *(undefined1 *)(*(long *)(this + 0x438) + 0x103) = 0;
  }
  return;
}
