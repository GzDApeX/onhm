// ==== _InitText @ 100285bf4 ====

/* DlgPVPBattleResult::_InitText() */

void __thiscall DlgPVPBattleResult::_InitText(DlgPVPBattleResult *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  long lVar4;
  
  puVar1 = PTR_s_instance_100f7db78;
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x4e0),"",0,
             0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x4e8),"",0,0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x4f0),"",0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x4f8);
  uVar2 = CStringManager::GetString(0x439);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x500);
  uVar2 = CStringManager::GetString(0x43a);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x508);
  uVar2 = CStringManager::GetString(0x43b);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x510);
  uVar2 = CStringManager::GetString(0x43c);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x518);
  uVar2 = CStringManager::GetString(0x43e);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x520);
  uVar2 = CStringManager::GetString(0x43f);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  return;
}
