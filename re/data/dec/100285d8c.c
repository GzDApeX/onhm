// ==== Reset @ 100285d8c ====

/* DlgPVPBattleResult::Reset() */

void __thiscall DlgPVPBattleResult::Reset(DlgPVPBattleResult *this)

{
  undefined *puVar1;
  
  puVar1 = PTR_s_instance_100f7db78;
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x4e0),"",0,
             0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x4e8),"",0,0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x4f0),"",0,0,0);
  FUN_100285ea0(this + 600);
  *(undefined1 *)(*(long *)(this + 0x260) + 0x103) = 0;
  FUN_100285ea0(this + 0x2a8);
  *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 0;
  FUN_100285ea0(this + 0x2f8);
  *(undefined1 *)(*(long *)(this + 0x300) + 0x103) = 0;
  FUN_100285ea0(this + 0x348);
  *(undefined1 *)(*(long *)(this + 0x350) + 0x103) = 0;
  FUN_100285ea0(this + 0x398);
  *(undefined1 *)(*(long *)(this + 0x3a0) + 0x103) = 0;
  FUN_100285ea0(this + 1000);
  *(undefined1 *)(*(long *)(this + 0x3f0) + 0x103) = 0;
  FUN_100285ea0(this + 0x438);
  *(undefined1 *)(*(long *)(this + 0x440) + 0x103) = 0;
  FUN_100285ea0(this + 0x488);
  *(undefined1 *)(*(long *)(this + 0x490) + 0x103) = 0;
  return;
}
